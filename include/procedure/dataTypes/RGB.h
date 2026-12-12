
#pragma once

#include <algorithm>
#include <cstdint>
#include <type_traits>

namespace procedure
{
    struct RGB
    {
        std::uint8_t r = 0;
        std::uint8_t g = 0;
        std::uint8_t b = 0;

        RGB() = default;

        RGB(std::uint8_t red, std::uint8_t green, std::uint8_t blue)
            : r(red), g(green), b(blue) {}

        void addClamped(int dr, int dg, int db,
                        int minVal = 0, int maxVal = 255)
        {
            r = static_cast<std::uint8_t>(
                std::clamp(static_cast<int>(r) + dr, minVal, maxVal));

            g = static_cast<std::uint8_t>(
                std::clamp(static_cast<int>(g) + dg, minVal, maxVal));

            b = static_cast<std::uint8_t>(
                std::clamp(static_cast<int>(b) + db, minVal, maxVal));
        }
    };

    // Memory layout guarantees
    static_assert(sizeof(RGB) == 3);
    static_assert(std::is_standard_layout_v<RGB>);

}
