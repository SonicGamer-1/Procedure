#include "dataTypes/Matrix.h"
#include "procedure/MatrixGenerator.h"
#include "procedure/MatrixPrinter.h"
#include "dataTypes/RGB.h"
#include "procedure/SmoothMatrix.h"
#include "input/MatrixImporter.h"

#include <iostream>

namespace
{
    constexpr int initialSeed = 42;
    constexpr std::size_t matrixSize = 128;
}

int main()
{
    int seed = initialSeed;
    Matrix<RGB> matrix(matrixSize, matrixSize, RGB(255, 128, 128));
    Matrix<RGB> smoothedMatrix = matrix; // Create a copy for smoothing
    modifyMatrix(matrix, seed);

    while (true)
    {
        std::cout << "\nCurrent seed: " << seed << "\n";
        std::cout << "Current matrix:\n";

        smoothedMatrix = matrix;             // Reset smoothedMatrix to the modified matrix
        smoothMatrix(smoothedMatrix, 0.75f); // Apply smoothing with a factor

        exportPPM(smoothedMatrix, "smoothed_output.ppm");
        exportPNG(smoothedMatrix, "smoothed_output.png", false);

        exportPPM(matrix, "output.ppm");
        exportPNG(matrix, "output.png", false);

        std::cout << "\nEnter a new seed (or -1 to exit): ";
        if (!(std::cin >> seed) || seed == -1)
            break;

        advanceSeed(seed);
        modifyMatrix(matrix, seed);
    }

    return 0;
}
