#include "procedure/SmoothMatrix.h"
#include <algorithm>
#include <cstdint>

namespace procedure
{
void smoothMatrix(Matrix<RGB> &matrix, float smoothingFactor, int radius, int passes)
{
    if (matrix.rows == 0 || matrix.cols == 0 || radius <= 0 || passes <= 0)
    {
        return;
    }

    smoothingFactor = std::clamp(smoothingFactor, 0.0f, 1.0f);
    if (smoothingFactor <= 0.0f)
    {
        return;
    }

    const float keepFactor = 1.0f - smoothingFactor;
    Matrix<RGB> source = matrix; // Allocate once and reuse across all passes

    for (int pass = 0; pass < passes; ++pass)
    {
        if (pass > 0)
        {
            source = matrix;
        }

        for (std::size_t row = 0; row < matrix.rows; ++row)
        {
            const std::size_t rStart = (row > static_cast<std::size_t>(radius)) ? row - radius : 0;
            const std::size_t rEnd = std::min(row + radius, matrix.rows - 1);

            for (std::size_t col = 0; col < matrix.cols; ++col)
            {
                const std::size_t cStart = (col > static_cast<std::size_t>(radius)) ? col - radius : 0;
                const std::size_t cEnd = std::min(col + radius, matrix.cols - 1);

                float sumR = 0.0f;
                float sumG = 0.0f;
                float sumB = 0.0f;
                float totalWeight = 0.0f;

                for (std::size_t nr = rStart; nr <= rEnd; ++nr)
                {
                    const int dr = static_cast<int>(nr) - static_cast<int>(row);

                    for (std::size_t nc = cStart; nc <= cEnd; ++nc)
                    {
                        if (nr == row && nc == col)
                        {
                            continue;
                        }

                        const int dc = static_cast<int>(nc) - static_cast<int>(col);
                        const int distSq = dr * dr + dc * dc;

                        // Inverse distance-squared weighting gives organic, rounded transitions
                        const float weight = 1.0f / static_cast<float>(distSq);

                        const RGB &neighbor = source(nr, nc);
                        sumR += neighbor.r * weight;
                        sumG += neighbor.g * weight;
                        sumB += neighbor.b * weight;
                        totalWeight += weight;
                    }
                }

                if (totalWeight > 0.0f)
                {
                    const float invWeight = smoothingFactor / totalWeight;
                    const RGB &current = source(row, col);

                    auto blend = [keepFactor, invWeight](std::uint8_t orig, float weightedSum) -> std::uint8_t
                    {
                        float val = orig * keepFactor + weightedSum * invWeight;
                        return static_cast<std::uint8_t>(std::clamp(val + 0.5f, 0.0f, 255.0f));
                    };

                    matrix(row, col) = RGB{
                        blend(current.r, sumR),
                        blend(current.g, sumG),
                        blend(current.b, sumB)};
                }
            }
            }
        }
    }
}
