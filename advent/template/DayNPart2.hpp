#pragma once

#include <string>
#include <string_view>
#include <utility>

#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

namespace advent {

struct DayNPart2 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day N Part 2";
    static constexpr std::string_view SOLUTION_ID = "Nb";
    static constexpr std::string_view INPUT_DIRECTORY = "dayN";

    std::string input;

    void process(std::string input) override { this->input = std::move(input); }

    std::string solve(Loadable::Token) const override { return input; }
};

} // namespace advent
