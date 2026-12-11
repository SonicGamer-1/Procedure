#include "procedure/MatrixGenerator.h"

#include <cstdint>
#include <cstdlib>

namespace procedure
{
namespace
{
    constexpr int channelChangeLimit = 50;
    constexpr int minimumChannelValue = 20;
    constexpr int maximumChannelValue = 220;

    int randomInt(int &seed)
    {
        advanceSeed(seed);
        return static_cast<int>(std::rand() + seed);
    }

    int randomSign(int &seed)
    {
        return (randomInt(seed) & 1) ? 1 : -1;
    }
}

void advanceSeed(int &seed)
{
    const std::uint32_t value = static_cast<std::uint32_t>(seed);
    seed = static_cast<int>((value * 1103515245u + 12345u + value * value) & 0x7fffffffu);
}

void modifyMatrix(Matrix<RGB> &matrix, int &seed)
{
    for (std::size_t row = 0; row < matrix.rows; ++row)
    {
        for (std::size_t column = 0; column < matrix.cols; ++column)
        {
            std::srand(seed);
            const int redChange = (randomInt(seed) % channelChangeLimit + 1) * randomSign(seed);
            const int greenChange = (randomInt(seed) % channelChangeLimit + 1) * randomSign(seed);
            const int blueChange = (randomInt(seed) % channelChangeLimit + 1) * randomSign(seed);
            matrix(row, column).addClamped(redChange, greenChange, blueChange, minimumChannelValue, maximumChannelValue);
            advanceSeed(seed);
        }
    }
    }
}
