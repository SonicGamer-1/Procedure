#include "MatrixPrinter.h"

#include <iostream>

void printMatrix(const Matrix<RGB> &matrix)
{
    for (std::size_t row = 0; row < matrix.rows; ++row)
    {
        for (std::size_t column = 0; column < matrix.cols; ++column)
        {
            const RGB &pixel = matrix(row, column);
            std::cout << "\033[48;2;" << static_cast<int>(pixel.r) << ";"
                      << static_cast<int>(pixel.g) << ";" << static_cast<int>(pixel.b)
                      << "m  \033[0m";
        }
        std::cout << "\n";
    }
}
