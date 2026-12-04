#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <string_view>

#include <advent/day1/NumberCounter.hpp>
#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

#include <junelib/StringUtil.hpp>

namespace advent {

struct Day1Part2 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day 1 Part 2";
    static constexpr std::string_view SOLUTION_ID = "1b";
    static constexpr std::string_view INPUT_DIRECTORY = "day1";

    NumberCounter counter;

    void process(std::string input) override {
        auto lines = june::strings::split(input, '\n');
        counter = NumberCounter::of_lines(june::strings::remove_blank(lines));
    }

    std::string solve(Loadable::Token) const override {
        static constexpr uint32_t BOTTOM_N = 3;
        return std::to_string(counter.n_product<std::ranges::less>(BOTTOM_N));
    }
};

} // namespace advent
