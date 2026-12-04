#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace advent {

class SquareCounter {
    enum class Tile : bool { Empty, Filled };

    using Row = std::vector<Tile>;
    using Grid = std::vector<Row>;

    Grid grid;
    std::size_t size;

    SquareCounter(Grid starting) : grid(std::move(starting)), size(grid.size() - 2) {}

    Tile get(int32_t row, int32_t col) const {
        return grid[row + 1][col + 1];
    }

    void set(int32_t row, int32_t col, Tile val) {
        grid[row + 1][col + 1] = val;
    }

    bool exists_axis_aligned_square(int32_t row, int32_t column, int32_t size) const {
        if (row - size < 0 || column - size < 0) {
            return false;
        }

        if (get(row, column) != Tile::Filled) {
            return false;
        }

        if (get(row - size, column) != Tile::Filled) {
            return false;
        }

        if (get(row, column - size) != Tile::Filled) {
            return false;
        }

        if (get(row - size, column - size) != Tile::Filled) {
            return false;
        }

        return true;
    }

    bool exists_rotated_square(int32_t row, int32_t column, int32_t dx, int32_t dy) const {
        if (dx <= 0 || dy < 0) {
            return false;
        }

        int32_t current_x = column;
        int32_t current_y = row;

        auto is_filled = [this](int32_t x, int32_t y) -> bool {
            return x >= 0 && y >= 0 && x < size && y < size && get(y, x) == Tile::Filled;
        };

        using Delta = std::pair<int32_t, int32_t>;
        std::array<Delta, 4> deltas{
            {{dx, dy}, {-dy, dx}, {-dx, -dy}, {dy, -dx}}
        };
        for (auto [dx_, dy_] : deltas) {
            current_x += dx_;
            current_y += dy_;
            if (!is_filled(current_x, current_y)) {
                return false;
            };
        }
        return true;
    }

public:
    static SquareCounter of_lines(std::span<const std::string> lines) {
        uint32_t input_length = lines.size();
        uint32_t padded_length = input_length + 2;
        SquareCounter counter({padded_length, Row(padded_length, Tile::Empty)});
        for (std::size_t row_index = 0; row_index < input_length; ++row_index) {
            const std::string& row = lines[row_index];
            if (row.size() != input_length) [[unlikely]] {
                throw std::runtime_error("Invalid, non-square input");
            }

            for (std::size_t col_index = 0; col_index < input_length; ++col_index) {
                const char col = row[col_index];

                if (col == '#') {
                    counter.set(row_index, col_index, Tile::Filled);
                }
            }
        }
        return counter;
    }

    uint32_t count_simple_squares() const {
        uint32_t count = 0;
        for (std::size_t row_index = 0; row_index < size; ++row_index) {
            for (std::size_t col_index = 0; col_index < size; ++col_index) {
                const Tile col = get(row_index, col_index);
                if (col != Tile::Filled) {
                    continue;
                }

                int32_t min_size = 1;
                int32_t max_size = std::min(row_index, col_index);
                for (int32_t size = min_size; size <= max_size; ++size) {
                    if (exists_axis_aligned_square(row_index, col_index, size)) {
                        ++count;
                    }
                }
            }
        }
        return count;
    }

    uint32_t count_rotated_squares() const {
        uint32_t count = 0;
        for (std::size_t row_index = 0; row_index < size; ++row_index) {
            for (std::size_t col_index = 0; col_index < size; ++col_index) {
                const Tile col = get(row_index, col_index);
                if (col != Tile::Filled) {
                    continue;
                }

                static constexpr int32_t min_dx = 1;
                static constexpr int32_t min_dy = 0;
                const int32_t max_dx = size - col_index;
                const int32_t max_dy = size - row_index;

                for (int32_t dx = min_dx; dx <= max_dx; ++dx) {
                    for (int32_t dy = min_dy; dy <= max_dy; ++dy) {
                        if (exists_rotated_square(row_index, col_index, dx, dy)) {
                            ++count;
                        }
                    }
                }
            }
        }
        return count;
    }
};

} // namespace advent
