#include "procedure/MatrixExporter.h"

#include "detail/ExternalProcess.h"
#include "detail/TemporaryDirectory.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace procedure
{
namespace
{
    bool checkedImageSize(const Matrix<RGB> &matrix, std::size_t &byteCount)
    {
        if (matrix.rows == 0 || matrix.cols == 0 ||
            matrix.cols > (std::numeric_limits<std::size_t>::max)() / matrix.rows)
        {
            return false;
        }

        const std::size_t pixelCount = matrix.rows * matrix.cols;
        if (pixelCount != matrix.data.size() ||
            pixelCount > (std::numeric_limits<std::size_t>::max)() / sizeof(RGB))
        {
            return false;
        }

        byteCount = pixelCount * sizeof(RGB);
        return byteCount <= static_cast<std::size_t>((std::numeric_limits<std::streamsize>::max)());
    }

    bool exportPPMFile(const Matrix<RGB> &matrix, const std::filesystem::path &filename)
    {
        std::size_t byteCount = 0;
        if (!checkedImageSize(matrix, byteCount))
        {
            return false;
        }

        std::ofstream file(filename, std::ios::binary);
        if (!file)
        {
            return false;
        }

        file << "P6\n"
             << matrix.cols << " " << matrix.rows << "\n255\n";
        if (!file)
        {
            return false;
        }

        file.write(reinterpret_cast<const char *>(matrix.dataPtr()),
                   static_cast<std::streamsize>(byteCount));
        return file.good();
    }
}

void printMatrix(const Matrix<RGB> &matrix)
{
    std::string buffer;
    for (std::size_t row = 0; row < matrix.rows; ++row)
    {
        for (std::size_t column = 0; column < matrix.cols; ++column)
        {
            const RGB &pixel = matrix(row, column);
            buffer += "\033[48;2;";
            buffer += std::to_string(pixel.r);
            buffer += ';';
            buffer += std::to_string(pixel.g);
            buffer += ';';
            buffer += std::to_string(pixel.b);
            buffer += "m  ";
        }
        buffer += "\033[0m\n";
    }

    std::cout << buffer;
}

bool exportPPM(const Matrix<RGB> &matrix, const std::string &filename)
{
    return exportPPMFile(matrix, std::filesystem::path(filename));
}

bool exportPNG(const Matrix<RGB> &matrix, const std::string &pngFilename, bool keepPPM)
{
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
    if (!exportPPMFile(matrix, ppmPath))
    {
        return false;
    }

    const std::vector<std::string> arguments{
        "ffmpeg", "-nostdin", "-y", "-loglevel", "error", "-i",
        ppmPath.u8string(), "-frames:v", "1", "-update", "1",
        std::filesystem::path(pngFilename).u8string()};
    return detail::runExternalProcess(arguments);
}
}
