#pragma once

#include <optional>
#include <string>
#include <string_view>

#include <advent/day3/SquareCounter.hpp>
#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

#include <junelib/StringUtil.hpp>

namespace advent {

struct Day3Part1 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day 3 Part 1";
    static constexpr std::string_view SOLUTION_ID = "3a";
    static constexpr std::string_view INPUT_DIRECTORY = "day3";

    std::optional<SquareCounter> puzzle;

    void process(std::string input) override {
        auto lines = june::strings::split(input, '\n');
        puzzle.emplace(SquareCounter::of_lines(june::strings::remove_blank(lines)));
    }

    std::string solve(Loadable::Token) const override {
        return std::to_string(puzzle->count_simple_squares());
    }
};

} // namespace advent
