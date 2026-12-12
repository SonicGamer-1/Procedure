
#pragma once

#include <algorithm>
#include <cstdint>
#include <cstddef>
#include <stdexcept>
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
            if (minVal < 0 || maxVal > 255 || minVal > maxVal)
            {
                throw std::invalid_argument("RGB clamp bounds must satisfy 0 <= min <= max <= 255");
            }

            r = static_cast<std::uint8_t>(
                std::clamp(static_cast<std::int64_t>(r) + dr,
                           static_cast<std::int64_t>(minVal),
                           static_cast<std::int64_t>(maxVal)));

            g = static_cast<std::uint8_t>(
                std::clamp(static_cast<std::int64_t>(g) + dg,
                           static_cast<std::int64_t>(minVal),
                           static_cast<std::int64_t>(maxVal)));

            b = static_cast<std::uint8_t>(
                std::clamp(static_cast<std::int64_t>(b) + db,
                           static_cast<std::int64_t>(minVal),
                           static_cast<std::int64_t>(maxVal)));
        }
    };

    static_assert(sizeof(RGB) == 3, "RGB must occupy exactly three bytes");
    static_assert(std::is_standard_layout_v<RGB>);
    static_assert(std::is_trivially_copyable_v<RGB>);
    static_assert(offsetof(RGB, r) == 0);
    static_assert(offsetof(RGB, g) == 1);
    static_assert(offsetof(RGB, b) == 2);

}
