
#include <gtest/gtest.h>
#include <tests/SolutionTestUtil.hpp>

#include <advent/day1/Day1Part1.hpp>
#include <advent/day1/Day1Part2.hpp>

TEST(Day1, Part1Small) {
    EXPECT_EQ(tests::run_small<advent::Day1Part1>(), "186276");
}

TEST(Day1, Part1Large) {
    EXPECT_EQ(tests::run_large<advent::Day1Part1>(), "33712536");
}

TEST(Day1, Part2Small) {
    EXPECT_EQ(tests::run_small<advent::Day1Part2>(), "193050");
}

TEST(Day1, Part2Large) {
    EXPECT_EQ(tests::run_large<advent::Day1Part2>(), "39373224");
}
