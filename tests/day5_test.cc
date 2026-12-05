#include <gtest/gtest.h>
#include <tests/SolutionTestUtil.hpp>

#include <advent/day5/Day5Part1.hpp>
#include <advent/day5/Day5Part2.hpp>

TEST(Day5, Part1Small) {
    EXPECT_EQ(tests::run_small<advent::Day5Part1>(), "4268");
}

TEST(Day5, Part1Large) {
    EXPECT_EQ(tests::run_large<advent::Day5Part1>(), "27045");
}

TEST(Day5, Part2Small) {
    EXPECT_EQ(tests::run_small<advent::Day5Part2>(), "35332647");
}

TEST(Day5, Part2Large) {
    EXPECT_EQ(tests::run_large<advent::Day5Part2>(), "40365486");
}
