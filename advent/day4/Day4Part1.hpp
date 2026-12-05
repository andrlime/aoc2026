#pragma once

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <advent/day4/ConflictPuzzle.hpp>
#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

#include <junelib/StringUtil.hpp>

namespace advent {

struct Day4Part1 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day 4 Part 1";
    static constexpr std::string_view SOLUTION_ID = "4a";
    static constexpr std::string_view INPUT_DIRECTORY = "day4";

    static constexpr std::size_t SMALL = 64;
    std::vector<ConflictPuzzle<SMALL>> puzzles;

    void process(std::string input) override {
        auto lines = june::strings::split(input, '\n');
        auto non_blank = june::strings::remove_blank(lines);
        puzzles = non_blank | std::views::transform(ConflictPuzzle<SMALL>::of_line)
                  | std::ranges::to<std::vector>();
    }

    std::string solve(Loadable::Token) const override {
        return std::to_string(
            std::ranges::fold_left(puzzles, 0, [](uint32_t acc, ConflictPuzzle<SMALL> current) {
                return acc + current.compute_minimum_letters();
            })
        );
    }
};

} // namespace advent
