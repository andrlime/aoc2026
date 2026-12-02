#pragma once

#include <algorithm>
#include <format>
#include <string>
#include <string_view>
#include <utility>

#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

#include <junelib/StringUtil.hpp>

namespace advent {

struct Day2Part2 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day 2 Part 2";
    static constexpr std::string_view SOLUTION_ID = "2b";
    static constexpr std::string_view INPUT_DIRECTORY = "day2";

    std::vector<RainbowPuzzle> puzzles;

    void process(std::string input) override {
        auto all_lines = june::strings::split(input, '\n');
        puzzles = all_lines | std::views::transform(RainbowPuzzle::of_line)
                  | std::ranges::to<std::vector>();
    }

    std::string solve(Loadable::Token) const override {
        return june::strings::strip(
            std::ranges::fold_left(
                puzzles, "", [](std::string acc, RainbowPuzzle current) {
                    return std::format(
                        "{}{} ", acc, current.get_maximal_distance()
                    );
                }
            )
        );
    }
};

} // namespace advent
