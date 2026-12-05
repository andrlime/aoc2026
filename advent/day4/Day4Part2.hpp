#pragma once

#include <string>
#include <string_view>
#include <utility>

#include <advent/day4/ConflictPuzzle.hpp>
#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

namespace advent {

struct Day4Part2 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day 4 Part 2";
    static constexpr std::string_view SOLUTION_ID = "4b";
    static constexpr std::string_view INPUT_DIRECTORY = "day4";

    static constexpr std::size_t LARGE = 1 << 15;
    std::optional<ConflictPuzzle<LARGE>> puzzle;

    void process(std::string input) override {
        auto lines = june::strings::split(input, '\n');
        puzzle.emplace(ConflictPuzzle<LARGE>::of_line(june::strings::join(lines)));
    }

    std::string solve(Loadable::Token) const override {
        return std::to_string(puzzle->compute_minimum_letters());
    }
};

} // namespace advent
