#pragma once

#include <algorithm>
#include <bitset>
#include <cstdint>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace advent {

template <std::size_t MaxCharCount> class ConflictPuzzle {
    struct IndexedCharacter {
        char val;
        std::size_t idx;

        std::pair<char, std::size_t> get() const {
            return {val, idx};
        }
    };

    std::vector<IndexedCharacter> puzzle;
    std::size_t length;
    std::size_t location_count;
    mutable std::bitset<MaxCharCount> conflicts;

    static constexpr char WILDCARD_CHARACTER = '?';

    explicit ConflictPuzzle(std::string_view p) : length(p.length()) {
        if (p.length() > MaxCharCount) {
            throw std::runtime_error("ConflictPuzzle: input is too long");
        }

        puzzle.reserve(MaxCharCount);
        for (std::size_t i = 0; i < length; ++i) {
            if (p[i] == WILDCARD_CHARACTER) {
                continue;
            }
            puzzle.emplace_back(p[i], i);
        }
        location_count = puzzle.size();
    }

public:
    static ConflictPuzzle of_line(const std::string& line) {
        return ConflictPuzzle(line);
    }

    uint32_t compute_minimum_letters() const {
        for (std::size_t idx0 = 0; idx0 < location_count; ++idx0) {
            const auto& [c0, i0] = puzzle[idx0].get();
            for (std::size_t idx1 = idx0 + 1; idx1 < location_count; ++idx1) {
                const auto& [c1, i1] = puzzle[idx1].get();
                if (c1 != c0) {
                    conflicts.set(i1 - i0);
                }
            }
        }

        auto period_works = [this](std::size_t period) -> bool {
            return std::ranges::none_of(
                std::views::iota(std::size_t{1}, length / period + 1),
                [&](std::size_t scalar) { return conflicts.test(scalar * period); }
            );
        };

        auto periods = std::views::iota(std::size_t{1}, length);
        if (auto it = std::ranges::find_if(periods, period_works); it != periods.end()) {
            return *it;
        }
        return length;
    }
};

} // namespace advent
