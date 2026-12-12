#pragma once

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace procedure
{
    template <typename T>
    struct Matrix
    {
        std::size_t rows;
        std::size_t cols;
        std::vector<T> data;

        Matrix(std::size_t rowCount, std::size_t columnCount, T initialValue = T())
            : rows(rowCount), cols(columnCount),
              data(checkedElementCount(rowCount, columnCount), initialValue) {}

        T &operator()(std::size_t row, std::size_t column) { return data[row * cols + column]; }
        const T &operator()(std::size_t row, std::size_t column) const { return data[row * cols + column]; }

        T *dataPtr() noexcept { return data.data(); }
        const T *dataPtr() const noexcept { return data.data(); }

        std::size_t width() const noexcept { return cols; }
        std::size_t height() const noexcept { return rows; }
        std::size_t stride() const noexcept { return cols; }

    private:
        static std::size_t checkedElementCount(std::size_t rowCount, std::size_t columnCount)
        {
            if (columnCount != 0 &&
                rowCount > (std::numeric_limits<std::size_t>::max)() / columnCount)
            {
                throw std::length_error("matrix dimensions overflow the addressable size");
            }

            return rowCount * columnCount;
        }
    };
}
