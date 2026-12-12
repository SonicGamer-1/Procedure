#include "procedure/MatrixGenerator.h"

#include <cstdint>
#include <random>

namespace procedure
{
namespace
{
    constexpr int channelChangeLimit = 50;
    constexpr int minimumChannelValue = 20;
    constexpr int maximumChannelValue = 220;

}

void advanceSeed(int &seed)
{
    const std::uint32_t value = static_cast<std::uint32_t>(seed);
    seed = static_cast<int>((value * 1103515245u + 12345u + value * value) & 0x7fffffffu);
}

void modifyMatrix(Matrix<RGB> &matrix, int &seed)
{
    std::mt19937 engine(static_cast<std::uint32_t>(seed));
    std::uniform_int_distribution<int> magnitudeDistribution(1, channelChangeLimit);
    std::uniform_int_distribution<int> signDistribution(0, 1);

    for (std::size_t row = 0; row < matrix.rows; ++row)
    {
        for (std::size_t column = 0; column < matrix.cols; ++column)
        {
            const auto change = [&]() {
                const int magnitude = magnitudeDistribution(engine);
                return signDistribution(engine) == 0 ? -magnitude : magnitude;
            };

            const int redChange = change();
            const int greenChange = change();
            const int blueChange = change();
            matrix(row, column).addClamped(redChange, greenChange, blueChange, minimumChannelValue, maximumChannelValue);
        }
    }

    advanceSeed(seed);
}
}
