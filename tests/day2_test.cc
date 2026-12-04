#include <string>

#include <gtest/gtest.h>
#include <tests/SolutionTestUtil.hpp>

#include <advent/day2/Day2Part1.hpp>
#include <advent/day2/Day2Part2.hpp>
#include <advent/day2/RainbowPuzzle.hpp>

namespace {

advent::RainbowPuzzle puzzle_of_line(const std::string& line) {
    return advent::RainbowPuzzle::of_line(line);
}

} // namespace

TEST(Day2, Part1Unit) {
    EXPECT_EQ(puzzle_of_line("obbvb").get_simple_distance(), 16);
    EXPECT_EQ(puzzle_of_line("roygbv").get_simple_distance(), 11);
    EXPECT_EQ(puzzle_of_line("vbgyor").get_simple_distance(), 30);
    EXPECT_EQ(puzzle_of_line("vvvvvv").get_simple_distance(), 35);
}

TEST(Day2, Part2Unit) {
    EXPECT_EQ(puzzle_of_line("rybryb").get_maximal_distance(), 32);
    EXPECT_EQ(puzzle_of_line("vrvbvg").get_maximal_distance(), 33);
    EXPECT_EQ(puzzle_of_line("groovyyoyo").get_maximal_distance(), 55);
    EXPECT_EQ(puzzle_of_line("roygbvroygbvroygbv").get_maximal_distance(), 103);
}

TEST(Day2, Part1Large) {
    EXPECT_EQ(tests::run_large<advent::Day2Part1>(), "3756");
}

TEST(Day2, Part2Large) {
    EXPECT_EQ(tests::run_large<advent::Day2Part2>(), "6247");
}
