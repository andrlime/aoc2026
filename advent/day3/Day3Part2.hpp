#pragma once

#include <optional>
#include <string>
#include <string_view>

#include <advent/day3/SquareCounter.hpp>
#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

#include <junelib/StringUtil.hpp>

namespace advent {

struct Day3Part2 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day 3 Part 2";
    static constexpr std::string_view SOLUTION_ID = "3b";
    static constexpr std::string_view INPUT_DIRECTORY = "day3";

    std::optional<SquareCounter> puzzle;

    void process(std::string input) override {
        auto lines = june::strings::split(input, '\n');
        puzzle.emplace(SquareCounter::of_lines(june::strings::remove_blank(lines)));
    }

    std::string solve(Loadable::Token) const override {
        return std::to_string(puzzle->count_rotated_squares());
    }
};

} // namespace advent
