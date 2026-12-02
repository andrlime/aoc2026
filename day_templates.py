"""Contents of the files generated for a new day."""

from string import Template


class DayTemplates:
    BUILD = Template("""\
load("@rules_cc//cc:defs.bzl", "cc_library")

cc_library(
    name = "day${day}",
    hdrs = ["Day${day}Part1.hpp", "Day${day}Part2.hpp"],
    include_prefix = "advent/day${day}",
    deps = ["//advent"],
    visibility = ["//:__pkg__", "//tests:__pkg__"],
)
""")

    SOLUTION = Template("""\
#pragma once

#include <string>
#include <string_view>
#include <utility>

#include <advent/Loadable.hpp>
#include <advent/Solvable.hpp>

namespace advent {

struct Day${day}Part${part} : public Loadable, public Solvable {
    static constexpr std::string_view SOLUTION_NAME = "Day ${day} Part ${part}";
    static constexpr std::string_view SOLUTION_ID = "${day}${letter}";
    static constexpr std::string_view INPUT_DIRECTORY = "day${day}";

    std::string input;

    void process(std::string input) override { this->input = std::move(input); }

    std::string solve(Loadable::Token) const override { return input; }
};

} // namespace advent
""")

    TEST_SOURCE = Template("""\
#include <gtest/gtest.h>

#include <advent/day${day}/Day${day}Part1.hpp>
#include <advent/day${day}/Day${day}Part2.hpp>
#include <tests/SolutionTestUtil.hpp>

TEST(Day${day}, Placeholder) { ASSERT_EQ(3 + 3, 6); }
""")

    TEST_TARGET = Template("""
cc_test(
    name = "day${day}_test",
    size = "small",
    srcs = ["day${day}_test.cc"],
    data = ["//inputs"],
    deps = [
        "//advent/day${day}",
        ":test_util",
        "@googletest//:gtest_main",
    ],
)
""")

    PART_LETTERS = {1: "a", 2: "b"}

    def render(self, day: int) -> dict[str, str]:
        """Return the contents of each generated file, keyed by file name."""
        files = {"BUILD.bazel": self.BUILD.substitute(day=day)}
        for part, letter in self.PART_LETTERS.items():
            files[f"Day{day}Part{part}.hpp"] = self.SOLUTION.substitute(
                day=day, part=part, letter=letter
            )
        return files

    def render_test_source(self, day: int) -> str:
        return self.TEST_SOURCE.substitute(day=day)

    def render_test_target(self, day: int) -> str:
        return self.TEST_TARGET.substitute(day=day)
