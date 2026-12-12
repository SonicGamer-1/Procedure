#include "procedure/input/MatrixImporter.h"

#include "detail/ExternalProcess.h"
#include "detail/TemporaryDirectory.h"

#include <charconv>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace procedure
{
namespace
{
    bool readToken(std::istream &file, std::string &token)
    {
        while (true)
        {
            int character = file.peek();
            while (character != std::char_traits<char>::eof() &&
                   std::isspace(static_cast<unsigned char>(character)))
            {
                file.get();
                character = file.peek();
            }

            if (character != '#')
            {
                break;
            }

            std::string comment;
            std::getline(file, comment);
        }

        if (file.peek() == std::char_traits<char>::eof())
        {
            return false;
        }

        token.clear();
        int character = file.peek();
        while (character != std::char_traits<char>::eof() &&
               !std::isspace(static_cast<unsigned char>(character)))
        {
            token.push_back(static_cast<char>(file.get()));
            character = file.peek();
        }

        return !token.empty();
    }

    template <typename Integer>
    bool parseInteger(const std::string &token, Integer &value)
    {
        if (token.empty())
        {
            return false;
        }

        const char *begin = token.data();
        const char *end = begin + token.size();
        const auto result = std::from_chars(begin, end, value);
        return result.ec == std::errc{} && result.ptr == end;
    }

    bool checkedImageSize(std::size_t rows, std::size_t cols, std::size_t bytesPerSample,
                          std::size_t &pixelCount, std::size_t &byteCount)
    {
        if (cols > (std::numeric_limits<std::size_t>::max)() / rows)
        {
            return false;
        }

        pixelCount = rows * cols;
        if (pixelCount > (std::numeric_limits<std::size_t>::max)() / 3)
        {
            return false;
        }

        const std::size_t sampleCount = pixelCount * 3;
        if (sampleCount > (std::numeric_limits<std::size_t>::max)() / bytesPerSample)
        {
            return false;
        }

        byteCount = sampleCount * bytesPerSample;
        return pixelCount <= std::vector<RGB>().max_size() &&
               byteCount <= static_cast<std::size_t>((std::numeric_limits<std::streamsize>::max)());
    }

    bool importPPMFile(Matrix<RGB> &matrix, const std::filesystem::path &ppmFilename)
    {
        std::ifstream file(ppmFilename, std::ios::binary);
        if (!file)
        {
            return false;
        }

        std::string token;
        if (!readToken(file, token) || token != "P6")
        {
            return false;
        }

        std::size_t cols = 0;
        std::size_t rows = 0;
        unsigned int maxValue = 0;
        if (!readToken(file, token) || !parseInteger(token, cols) ||
            !readToken(file, token) || !parseInteger(token, rows) ||
            !readToken(file, token) || !parseInteger(token, maxValue) ||
            cols == 0 || rows == 0 || maxValue == 0 || maxValue > 65535)
        {
            return false;
        }

        const int separator = file.get();
        if (separator == std::char_traits<char>::eof() ||
            !std::isspace(static_cast<unsigned char>(separator)))
        {
            return false;
        }
        if (separator == '\r' && file.peek() == '\n')
        {
            file.get();
        }

        std::size_t pixelCount = 0;
        std::size_t byteCount = 0;
        const std::size_t bytesPerSample = maxValue < 256 ? 1 : 2;
        if (!checkedImageSize(rows, cols, bytesPerSample, pixelCount, byteCount))
        {
            return false;
        }

        Matrix<RGB> loaded(rows, cols);
        const auto scale = [maxValue](unsigned int channel) {
            return static_cast<std::uint8_t>((channel * 255u + maxValue / 2u) / maxValue);
        };
        if (bytesPerSample == 1)
        {
            file.read(reinterpret_cast<char *>(loaded.dataPtr()),
                      static_cast<std::streamsize>(byteCount));
            if (static_cast<std::size_t>(file.gcount()) != byteCount)
            {
                return false;
            }

            for (RGB &pixel : loaded.data)
            {
                if (pixel.r > maxValue || pixel.g > maxValue || pixel.b > maxValue)
                {
                    return false;
                }

                pixel.r = scale(pixel.r);
                pixel.g = scale(pixel.g);
                pixel.b = scale(pixel.b);
            }
        }
        else
        {
            if (byteCount > std::vector<unsigned char>().max_size())
            {
                return false;
            }

            std::vector<unsigned char> bytes(byteCount);
            file.read(reinterpret_cast<char *>(bytes.data()),
                      static_cast<std::streamsize>(byteCount));
            if (static_cast<std::size_t>(file.gcount()) != byteCount)
            {
                return false;
            }

            for (std::size_t pixelIndex = 0; pixelIndex < pixelCount; ++pixelIndex)
            {
                const std::size_t offset = pixelIndex * 6;
                const auto sample = [&bytes, offset](std::size_t channel) {
                    const std::size_t sampleOffset = offset + channel * 2;
                    return (static_cast<unsigned int>(bytes[sampleOffset]) << 8) |
                           static_cast<unsigned int>(bytes[sampleOffset + 1]);
                };
                const unsigned int red = sample(0);
                const unsigned int green = sample(1);
                const unsigned int blue = sample(2);
                if (red > maxValue || green > maxValue || blue > maxValue)
                {
                    return false;
                }

                loaded.data[pixelIndex] = RGB{scale(red), scale(green), scale(blue)};
            }
        }

        matrix = std::move(loaded);
        return true;
    }
}

bool importPPM(Matrix<RGB> &matrix, const std::string &ppmFilename)
{
    return importPPMFile(matrix, std::filesystem::path(ppmFilename));
}

bool importPNG(Matrix<RGB> &matrix, const std::string &pngFilename, bool keepPPM)
{
    std::error_code error;
    if (!std::filesystem::exists(pngFilename, error) || error)
    {
        return false;
    }

    detail::TemporaryDirectory temporaryDirectory;
    if (!temporaryDirectory.create())
    {
        return false;
    }
    if (keepPPM)
    {
        temporaryDirectory.retain();
    }

    const std::filesystem::path ppmPath = temporaryDirectory.path() / "converted.ppm";
    const std::vector<std::string> arguments{
        "ffmpeg", "-nostdin", "-y", "-loglevel", "error", "-i",
        std::filesystem::path(pngFilename).u8string(), "-pix_fmt", "rgb24",
        "-frames:v", "1", "-f", "image2", ppmPath.u8string()};

    return detail::runExternalProcess(arguments) && importPPMFile(matrix, ppmPath);
}
}
