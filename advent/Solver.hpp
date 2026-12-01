#pragma once

#include "Loadable.hpp"
#include "Solvable.hpp"

#include <concepts>
#include <filesystem>
#include <functional>
#include <memory>
#include <print>
#include <string_view>
#include <utility>

#include <junelib/Timing.hpp>

namespace advent {

inline constexpr std::string_view INPUTS_FOLDER_NAME = "./inputs";

template <typename T>
concept ValidSolution = std::derived_from<T, Loadable>
                        && std::derived_from<T, Solvable> && requires(T) {
                               {
                                   T::SOLUTION_NAME
                               } -> std::convertible_to<std::string_view>;
                               {
                                   T::SOLUTION_ID
                               } -> std::convertible_to<std::string_view>;
                               {
                                   T::INPUT_DIRECTORY
                               } -> std::convertible_to<std::string_view>;
                           };

template <ValidSolution... Ts> struct SolutionList {};

class Solver {
public:
    using Runnable = std::function<void(InputType)>;

    template <ValidSolution... Ts> static Runnable
    get(SolutionList<Ts...>, std::string_view id) {
        Runnable result;
        (void)((id == Ts::SOLUTION_ID && (result = make_runnable<Ts>(), true))
               || ...);
        return result;
    }

protected:
    Solver() = default;

private:
    template <ValidSolution T> static Runnable make_runnable() {
        return
            [](InputType input) { Solver{}.run(std::make_unique<T>(), input); };
    }

    template <ValidSolution T> void
    run(std::unique_ptr<T> soln, InputType input) {
        auto [token, parse_duration] =
            june::ChronoTimer::time_function([&soln, input] {
                return soln->load(
                    std::filesystem::path(INPUTS_FOLDER_NAME)
                        / T::INPUT_DIRECTORY,
                    input
                );
            });

        const auto [result, run_duration] =
            june::ChronoTimer::time_function([&soln, &token] {
                return soln->solve(std::move(token));
            });

        std::println("{}", T::SOLUTION_NAME);
        std::println("Solution: {}", result);
        std::println("Parsetime: {}", parse_duration.to_string());
        std::println("Runtime: {}", run_duration.to_string());
    }
};

} // namespace advent
