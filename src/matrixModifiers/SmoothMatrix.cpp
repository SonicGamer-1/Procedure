#include "procedure/SmoothMatrix.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace procedure
{
void smoothMatrix(Matrix<RGB> &matrix, float smoothingFactor, int radius, int passes)
{
    if (!std::isfinite(smoothingFactor))
    {
        throw std::invalid_argument("smoothing factor must be finite");
    }

    if (matrix.rows == 0 || matrix.cols == 0 || radius <= 0 || passes <= 0)
    {
        return;
    }

    smoothingFactor = std::clamp(smoothingFactor, 0.0f, 1.0f);
    if (smoothingFactor == 0.0f)
    {
        return;
    }

    const double keepFactor = 1.0 - static_cast<double>(smoothingFactor);
    std::vector<RGB> source = matrix.data;
    const std::size_t radiusValue = static_cast<std::size_t>(radius);

    for (int pass = 0; pass < passes; ++pass)
    {
        for (std::size_t row = 0; row < matrix.rows; ++row)
        {
            const std::size_t rStart = row - std::min(row, radiusValue);
            const std::size_t rEnd = row + std::min(radiusValue, matrix.rows - 1 - row);

            for (std::size_t col = 0; col < matrix.cols; ++col)
            {
                const std::size_t cStart = col - std::min(col, radiusValue);
                const std::size_t cEnd = col + std::min(radiusValue, matrix.cols - 1 - col);

                double sumR = 0.0;
                double sumG = 0.0;
                double sumB = 0.0;
                double totalWeight = 0.0;

                for (std::size_t nr = rStart; nr <= rEnd; ++nr)
                {
                    const std::uint64_t dr = nr > row ? nr - row : row - nr;

                    for (std::size_t nc = cStart; nc <= cEnd; ++nc)
                    {
                        if (nr == row && nc == col)
                        {
                            continue;
                        }

                        const std::uint64_t dc = nc > col ? nc - col : col - nc;
                        const std::uint64_t distanceSquared = dr * dr + dc * dc;
                        const double weight = 1.0 / static_cast<double>(distanceSquared);
                        const RGB &neighbor = source[nr * matrix.cols + nc];

                        sumR += neighbor.r * weight;
                        sumG += neighbor.g * weight;
                        sumB += neighbor.b * weight;
                        totalWeight += weight;
                    }
                }

                if (totalWeight > 0.0)
                {
                    const double invWeight = smoothingFactor / totalWeight;
                    const RGB &current = source[row * matrix.cols + col];

                    const auto blend = [keepFactor, invWeight](std::uint8_t original, double weightedSum) {
                        const double value = original * keepFactor + weightedSum * invWeight;
                        return static_cast<std::uint8_t>(
                            std::clamp(value + 0.5, 0.0, 255.0));
                    };

                    matrix(row, col) = RGB{
                        blend(current.r, sumR),
                        blend(current.g, sumG),
                        blend(current.b, sumB)};
                }
            }
        }

        if (pass + 1 < passes)
        {
            source = matrix.data;
        }
    }
}
}
