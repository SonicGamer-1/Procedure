#pragma once

#include <cstddef>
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
            : rows(rowCount), cols(columnCount), data(rowCount * columnCount, initialValue) {}

        T &operator()(std::size_t row, std::size_t column) { return data[row * cols + column]; }
        const T &operator()(std::size_t row, std::size_t column) const { return data[row * cols + column]; }

        T *dataPtr() { return data.data(); }
        const T *dataPtr() const { return data.data(); }

        std::size_t width() const { return cols; }
        std::size_t height() const { return rows; }
        std::size_t stride() const { return cols; }
    };
}
