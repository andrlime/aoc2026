#include <print>
#include <stdexcept>
#include <string_view>

#include <advent/day1/Day1Part1.hpp>
#include <advent/day1/Day1Part2.hpp>
#include <advent/day2/Day2Part1.hpp>
#include <advent/day2/Day2Part2.hpp>
#include <advent/day3/Day3Part1.hpp>
#include <advent/day3/Day3Part2.hpp>
#include <advent/day4/Day4Part1.hpp>
#include <advent/day4/Day4Part2.hpp>
#include <advent/day5/Day5Part1.hpp>
#include <advent/day5/Day5Part2.hpp>
#include <advent/sample/ExampleSolution.hpp>
#include <advent/Solver.hpp>

namespace {

using AllSolutions = advent::SolutionList<
    advent::ExampleSolution, advent::Day1Part1, advent::Day1Part2, advent::Day2Part1,
    advent::Day2Part2, advent::Day3Part1, advent::Day3Part2, advent::Day4Part1, advent::Day4Part2,
    advent::Day5Part1, advent::Day5Part2>;

advent::Solver::Runnable get_solution(std::string_view id) {
    return advent::Solver::get(AllSolutions{}, id);
}

} // namespace

int main(int argc, char** argv) try {
    advent::Cli cli{argc, argv};
    advent::Solver::Runnable solution = get_solution(cli.solution_id);
    if (!solution) {
        advent::Cli::print_help_text();
        return 0;
    }
    solution(cli.input_type);
    return 0;
} catch (std::runtime_error& e) { std::println("aoc: {}", e.what()); } catch (...) {
    std::println("aoc: uncaught exception");
}
