#pragma once

#include <string>
#include <utility>

#include <advent/Cli.hpp>

namespace tests {

template <typename T> std::string run(advent::InputType input) {
    T solution;
    auto token =
        solution.load("inputs/" + std::string(T::INPUT_DIRECTORY), input);
    return solution.solve(std::move(token));
}

template <typename T> std::string run_small() {
    return run<T>(advent::InputType::Small);
}

template <typename T> std::string run_large() {
    return run<T>(advent::InputType::Large);
}

} // namespace tests
