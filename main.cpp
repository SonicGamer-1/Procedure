#include "Matrix.h"
#include "MatrixGenerator.h"
#include "MatrixPrinter.h"
#include "RGB.h"

#include <iostream>

namespace
{
constexpr int initialSeed = 42;
constexpr std::size_t matrixSize = 256;
}

int main()
{
    int seed = initialSeed;
    Matrix<RGB> matrix(matrixSize, matrixSize, RGB(128, 128, 128));
    modifyMatrix(matrix, seed);

    while (true)
    {
        std::cout << "\nCurrent seed: " << seed << "\n";
        std::cout << "Current matrix:\n";
        printMatrix(matrix);

        std::cout << "\nEnter a new seed (or -1 to exit): ";
        if (!(std::cin >> seed) || seed == -1)
            break;

        advanceSeed(seed);
        modifyMatrix(matrix, seed);
    }

    return 0;
}
