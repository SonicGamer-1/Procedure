#include "procedure/MatrixPrinter.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <vector>
#include <iostream>

namespace procedure
{
void printMatrix(const Matrix<RGB> &matrix)
{
    // Reserve ~22 bytes per pixel + 1 newline per row to avoid reallocations
    std::string buffer;
    buffer.reserve(matrix.rows * (matrix.cols * 22 + 1));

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
            buffer += "m  "; // Two spaces for a square aspect ratio
        }
        buffer += "\033[0m\n"; // Reset color once at the end of each row
    }

    std::cout << buffer;
}

bool exportPPM(const Matrix<RGB> &matrix, const std::string &filename)
{
    if (matrix.rows == 0 || matrix.cols == 0)
    {
        return false;
    }

    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open())
    {
        return false;
    }

    file << "P6\n"
         << matrix.cols << " " << matrix.rows << "\n255\n";

    std::vector<unsigned char> buffer;
    buffer.reserve(matrix.rows * matrix.cols * 3);

    for (std::size_t row = 0; row < matrix.rows; ++row)
    {
        for (std::size_t col = 0; col < matrix.cols; ++col)
        {
            const RGB &pixel = matrix(row, col);
            buffer.push_back(static_cast<unsigned char>(pixel.r));
            buffer.push_back(static_cast<unsigned char>(pixel.g));
            buffer.push_back(static_cast<unsigned char>(pixel.b));
        }
    }

    file.write(reinterpret_cast<const char *>(buffer.data()), static_cast<std::streamsize>(buffer.size()));
    return file.good();
}

bool exportPNG(const Matrix<RGB> &matrix, const std::string &pngFilename, bool keepPPM)
{
    std::string ppmFilename = pngFilename + ".temp.ppm";

    if (!exportPPM(matrix, ppmFilename))
    {
        return false;
    }

    std::string cmd = "ffmpeg -y -loglevel error -i \"" + ppmFilename + "\" -frames:v 1 -update 1 \"" + pngFilename + "\" -y";
    int result = std::system(cmd.c_str());

    if (!keepPPM)
    {
        std::error_code ec;
        std::filesystem::remove(ppmFilename, ec);
    }

    return result == 0;
}
}
