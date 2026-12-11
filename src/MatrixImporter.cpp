#include "procedure/input/MatrixImporter.h"
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace procedure
{
namespace
{
    void skipCommentsAndWhitespace(std::ifstream &file)
    {
        while (true)
        {
            while (std::isspace(static_cast<unsigned char>(file.peek())))
            {
                file.get();
            }
            if (file.peek() == '#')
            {
                std::string comment;
                std::getline(file, comment);
            }
            else
            {
                break;
            }
        }
    }
} // namespace

bool importPPM(Matrix<RGB> &matrix, const std::string &ppmFilename)
{
    std::ifstream file(ppmFilename, std::ios::binary);
    if (!file.is_open())
    {
        return false;
    }

    std::string magic;
    file >> magic;
    if (magic != "P6")
    {
        return false; // Only binary RGB PPM (P6) is supported
    }

    skipCommentsAndWhitespace(file);
    std::size_t cols = 0;
    file >> cols;

    skipCommentsAndWhitespace(file);
    std::size_t rows = 0;
    file >> rows;

    skipCommentsAndWhitespace(file);
    int maxVal = 0;
    file >> maxVal;

    // Consume the single whitespace character right before the binary pixel payload
    file.get();

    if (!file || cols == 0 || rows == 0 || maxVal <= 0 || maxVal > 255)
    {
        return false;
    }

    const std::size_t totalBytes = rows * cols * 3;
    std::vector<unsigned char> buffer(totalBytes);
    file.read(reinterpret_cast<char *>(buffer.data()), static_cast<std::streamsize>(totalBytes));
    file.close(); // Close immediately so Windows does not lock the file

    if (static_cast<std::size_t>(file.gcount()) != totalBytes)
    {
        return false;
    }

    // Resize your Matrix<RGB> to match the loaded image dimensions
    matrix = Matrix<RGB>(rows, cols);

    std::size_t idx = 0;
    for (std::size_t row = 0; row < rows; ++row)
    {
        for (std::size_t col = 0; col < cols; ++col)
        {
            matrix(row, col) = RGB{
                static_cast<std::uint8_t>(buffer[idx]),
                static_cast<std::uint8_t>(buffer[idx + 1]),
                static_cast<std::uint8_t>(buffer[idx + 2])};
            idx += 3;
        }
    }

    return true;
}

bool importPNG(Matrix<RGB> &matrix, const std::string &pngFilename, bool keepPPM)
{
    if (!std::filesystem::exists(pngFilename))
    {
        return false;
    }

    std::filesystem::path tempPath = std::filesystem::path(pngFilename).replace_extension(".import.ppm");
    std::string ppmFilename = tempPath.string();

    // Convert PNG to 8-bit RGB binary PPM (P6) using FFmpeg
    std::string cmd = "ffmpeg -nostdin -y -loglevel error -i \"" + pngFilename + "\" -pix_fmt rgb24 -frames:v 1 -update 1 \"" + ppmFilename + "\" -y";
    int result = std::system(cmd.c_str());

    bool loaded = false;
    if (result == 0)
    {
        loaded = importPPM(matrix, ppmFilename);
    }

    if (!keepPPM)
    {
        std::error_code ec;
        std::filesystem::remove(tempPath, ec);
    }

    return loaded;
}
}
