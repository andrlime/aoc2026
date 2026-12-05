#include <string>

#include <gtest/gtest.h>
#include <tests/SolutionTestUtil.hpp>

#include <advent/day4/ConflictPuzzle.hpp>
#include <advent/day4/Day4Part1.hpp>
#include <advent/day4/Day4Part2.hpp>

namespace {

uint32_t minimum_letters(const std::string& line) {
    return advent::ConflictPuzzle<64>::of_line(line).compute_minimum_letters();
}

} // namespace

TEST(Day4, Part1Unit) {
    EXPECT_EQ(minimum_letters("rgbrgbrgbr"), 3);
    EXPECT_EQ(minimum_letters("?rv"), 2);
    EXPECT_EQ(minimum_letters("o??v???y"), 5);
    EXPECT_EQ(minimum_letters("??bg?v??"), 4);
    EXPECT_EQ(minimum_letters("??b?????"), 1);
    EXPECT_EQ(minimum_letters("???"), 1);
}

TEST(Day4, Part1Large) {
    EXPECT_EQ(tests::run_large<advent::Day4Part1>(), "8126");
}

TEST(Day4, Part2Small) {
    EXPECT_EQ(tests::run_small<advent::Day4Part2>(), "16");
}

TEST(Day4, Part2Large) {
    EXPECT_EQ(tests::run_large<advent::Day4Part2>(), "1746");
}
