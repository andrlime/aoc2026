#pragma once

#include <algorithm>
#include <functional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

#include <advent/day5/MicrowaveSolver.hpp>
#include <advent/day5/Operation.hpp>
#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

#include <junelib/StringUtil.hpp>

namespace advent {

struct Day5Part1 : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day 5 Part 1";
    static constexpr std::string_view SOLUTION_ID = "5a";
    static constexpr std::string_view INPUT_DIRECTORY = "day5";

    static constexpr uint32_t STARTING_VALUE = 0;
    std::vector<Operation> ops;

    void process(std::string input) override {
        auto buttons = june::strings::split(june::strings::strip(input), ' ');
        ops =
            buttons | std::views::transform(Operation::of_button) | std::ranges::to<std::vector>();
        ops.push_back(Operation::nop());
    }

    std::string solve(Loadable::Token) const override {
        const std::unordered_set<uint32_t> reachable =
            MicrowaveSolver::search_shallow(STARTING_VALUE, ops);
        return std::to_string(std::ranges::fold_left(reachable, 0, std::plus<>{}));
    }
};

} // namespace advent
