#pragma once

#include <algorithm>
#include <iostream>
#include <ranges>
#include <span>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace advent {

struct NumberCounter {
    std::unordered_map<uint32_t, uint32_t> counts;
    using SingleCount = std::pair<uint32_t, uint32_t>;

    static NumberCounter of_lines(std::span<const std::string> lines) {
        NumberCounter c;
        std::ranges::for_each(lines, [&c](const std::string& line) {
            c.counts[std::stoul(line)]++;
        });
        return c;
    }

    template <typename Comparator = std::ranges::greater> uint32_t
    n_product(uint32_t n, Comparator comp = {}) const {
        std::vector<SingleCount> pairs(counts.begin(), counts.end());
        std::ranges::partial_sort(
            pairs.begin(), pairs.begin() + n, pairs.end(), comp,
            &SingleCount::second
        );
        return std::ranges::fold_left(
            pairs | std::views::take(n), 1,
            [](uint32_t acc, SingleCount current) {
                return acc * current.first;
            }
        );
    }
};

} // namespace advent
