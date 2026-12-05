#pragma once

#include <cstdint>
#include <stack>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

#include <advent/day5/Operation.hpp>

namespace advent {

struct MicrowaveSolver {
    static std::unordered_set<uint32_t>
    search_shallow(uint32_t starting_value, std::span<const Operation> ops, uint32_t budget = 3) {
        std::unordered_set<uint32_t> visited;

        // value, budget
        using Neighbor = std::pair<uint32_t, uint32_t>;
        std::stack<Neighbor> stack;
        stack.push({starting_value, budget});

        while (!stack.empty()) {
            auto [next_value, next_budget] = stack.top();
            stack.pop();
            visited.insert(next_value);
            if (next_budget == 0) {
                continue;
            }

            for (const Operation& op : ops) {
                stack.push({op.apply(next_value), next_budget - 1});
            }
        }

        return visited;
    }

    static std::unordered_set<uint32_t>
    search(uint32_t starting_value, std::span<const Operation> ops) {
        std::unordered_set<uint32_t> visited;
        std::stack<uint32_t> stack;
        stack.push(starting_value);

        while (!stack.empty()) {
            const uint32_t next_value = stack.top();
            stack.pop();
            visited.insert(next_value);

            for (const Operation& op : ops) {
                const uint32_t computed_next = op.apply(next_value);
                if (computed_next >= 10000 || visited.contains(computed_next)) {
                    continue;
                }

                stack.push(computed_next);
            }
        }

        return visited;
    }
};

} // namespace advent
