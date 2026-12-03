#include <array>
#include <string>
#include <utility>

#include <gtest/gtest.h>
#include <tests/SolutionTestUtil.hpp>

#include <advent/day3/Day3Part1.hpp>
#include <advent/day3/Day3Part2.hpp>
#include <advent/day3/SquareCounter.hpp>

namespace {

template <typename... Ts> advent::SquareCounter puzzle_of_lines(Ts&&... lines) {
    const std::array<std::string, sizeof...(Ts)> rows{std::string(std::forward<Ts>(lines))...};
    return advent::SquareCounter::of_lines(rows);
}

} // namespace

TEST(Day3, Part1Unit) {
    EXPECT_EQ(
        puzzle_of_lines("#...#", ".....", ".....", ".....", "#...#").count_simple_squares(), 1
    );
    EXPECT_EQ(
        puzzle_of_lines(".#..#", ".....", ".....", ".#..#", ".....").count_simple_squares(), 1
    );
    EXPECT_EQ(
        puzzle_of_lines(".....", ".....", ".##..", ".##..", ".....").count_simple_squares(), 1
    );
    EXPECT_EQ(
        puzzle_of_lines("#.###", ".##.#", "##.##", ".#.#.", ".##.#").count_simple_squares(), 1
    );

    EXPECT_EQ(puzzle_of_lines("#..#", ".##.", ".##.", "#..#").count_simple_squares(), 2);
    EXPECT_EQ(
        puzzle_of_lines("#...#", ".....", "..#.#", ".....", "#.#.#").count_simple_squares(), 2
    );
    EXPECT_EQ(
        puzzle_of_lines("#...#..", ".......", "..#...#", ".......", "#...#..", ".......", "..#...#")
            .count_simple_squares(),
        2
    );
    EXPECT_EQ(
        puzzle_of_lines(".##..", ".##.#", ".....", "#.##.", "..##.").count_simple_squares(), 2
    );

    EXPECT_EQ(
        puzzle_of_lines("#.#.#", ".....", "#.#.#", ".....", "#.#.#").count_simple_squares(), 5
    );
    EXPECT_EQ(
        puzzle_of_lines("#####", "#####", "#####", "#####", "#####").count_simple_squares(), 30
    );
}

TEST(Day3, Part2Unit) {
    EXPECT_EQ(
        puzzle_of_lines("#...#", ".....", ".....", ".....", "#...#").count_rotated_squares(), 1
    );
    EXPECT_EQ(
        puzzle_of_lines(".#...", "....#", ".....", "#....", "...#.").count_rotated_squares(), 1
    );
    EXPECT_EQ(
        puzzle_of_lines("..#..", ".....", "#...#", ".....", "..#..").count_rotated_squares(), 1
    );
    EXPECT_EQ(
        puzzle_of_lines("....#..", ".......", "#......", ".......", "......#", ".......", "..#....")
            .count_rotated_squares(),
        1
    );
    EXPECT_EQ(
        puzzle_of_lines("#..#..#", ".......", ".......", "#..#..#", ".......", ".......", "#..#..#")
            .count_rotated_squares(),
        6
    );
    EXPECT_EQ(
        puzzle_of_lines("..#....", "....#..", ".#....#", "...#...", "#....#.", "..#....", "....#..")
            .count_rotated_squares(),
        6
    );
    EXPECT_EQ(
        puzzle_of_lines("#.###", ".##.#", "##.##", ".#.#.", ".##.#").count_rotated_squares(), 5
    );
    EXPECT_EQ(
        puzzle_of_lines("#######", "#######", "#######", "#######", "#######", "#######", "#######")
            .count_rotated_squares(),
        196
    );
}

TEST(Day3, Part1Large) {
    EXPECT_EQ(tests::run_large<advent::Day3Part1>(), "368");
}

TEST(Day3, Part2Large) {
    EXPECT_EQ(tests::run_large<advent::Day3Part2>(), "2072");
}
