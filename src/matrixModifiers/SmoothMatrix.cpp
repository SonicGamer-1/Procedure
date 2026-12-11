#include "procedure/SmoothMatrix.h"
#include <algorithm>
#include <cstdint>

void smoothMatrix(Matrix<RGB> &matrix, float smoothingFactor)
{
    if (matrix.rows == 0 || matrix.cols == 0)
    {
        return;
    }

    // Clamp smoothingFactor to [0.0, 1.0]: 0 = no change, 1 = full neighbor average
    smoothingFactor = std::clamp(smoothingFactor, 0.0f, 1.0f);
    if (smoothingFactor <= 0.0f)
    {
        return;
    }

    // Read from an unmodified snapshot so updates happen simultaneously
    const Matrix<RGB> source = matrix;

    for (std::size_t row = 0; row < matrix.rows; ++row)
    {
        for (std::size_t col = 0; col < matrix.cols; ++col)
        {
            float sumR = 0.0f;
            float sumG = 0.0f;
            float sumB = 0.0f;
            int neighborCount = 0;

            // Sample 3x3 neighborhood around (row, col), skipping out-of-bounds edges
            const std::size_t rStart = (row > 0) ? row - 1 : 0;
            const std::size_t rEnd = std::min(row + 1, matrix.rows - 1);
            const std::size_t cStart = (col > 0) ? col - 1 : 0;
            const std::size_t cEnd = std::min(col + 1, matrix.cols - 1);

            for (std::size_t nr = rStart; nr <= rEnd; ++nr)
            {
                for (std::size_t nc = cStart; nc <= cEnd; ++nc)
                {
                    if (nr == row && nc == col)
                    {
                        continue; // Exclude center pixel to get pure neighbor average
                    }
                    const RGB &neighbor = source(nr, nc);
                    sumR += static_cast<float>(neighbor.r);
                    sumG += static_cast<float>(neighbor.g);
                    sumB += static_cast<float>(neighbor.b);
                    ++neighborCount;
                }
            }

            if (neighborCount > 0)
            {
                const float avgR = sumR / static_cast<float>(neighborCount);
                const float avgG = sumG / static_cast<float>(neighborCount);
                const float avgB = sumB / static_cast<float>(neighborCount);

                const RGB &current = source(row, col);

                // Linear interpolation: current * (1 - factor) + neighborAvg * factor
                auto blend = [smoothingFactor](uint8_t orig, float avg) -> uint8_t
                {
                    float val = static_cast<float>(orig) * (1.0f - smoothingFactor) + avg * smoothingFactor;
                    return static_cast<uint8_t>(std::clamp(val + 0.5f, 0.0f, 255.0f));
                };

                matrix(row, col) = RGB{
                    blend(current.r, avgR),
                    blend(current.g, avgG),
                    blend(current.b, avgB)};
            }
        }
    }
}
