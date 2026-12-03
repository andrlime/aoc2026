#pragma once

#include <algorithm>
#include <format>
#include <string>
#include <string_view>
#include <utility>

#include <advent/day2/RainbowPuzzle.hpp>
#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

#include <junelib/StringUtil.hpp>

namespace advent {

struct Day2Part2 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day 2 Part 2";
    static constexpr std::string_view SOLUTION_ID = "2b";
    static constexpr std::string_view INPUT_DIRECTORY = "day2";

    std::optional<RainbowPuzzle> puzzle;

    void process(std::string input) override {
        auto all_lines = june::strings::split(input, '\n');
        puzzle.emplace(RainbowPuzzle::of_line(all_lines[0]));
    }

    std::string solve(Loadable::Token) const override {
        return std::to_string(puzzle->get_maximal_distance());
    }
};

} // namespace advent
