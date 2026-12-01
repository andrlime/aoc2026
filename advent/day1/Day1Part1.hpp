#pragma once

#include <string>
#include <string_view>
#include <utility>

#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

namespace advent {

struct Day1Part1 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day 1 Part 1";
    static constexpr std::string_view SOLUTION_ID = "1a";
    static constexpr std::string_view INPUT_DIRECTORY = "day1";

    std::string input;

    void process(std::string input) override { this->input = std::move(input); }

    std::string solve(Loadable::Token) const override { return input; }
};

} // namespace advent
