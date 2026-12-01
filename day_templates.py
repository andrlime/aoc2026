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
    visibility = ["//:__pkg__"],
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

    PART_LETTERS = {1: "a", 2: "b"}

    def render(self, day: int) -> dict[str, str]:
        """Return the contents of each generated file, keyed by file name."""
        files = {"BUILD.bazel": self.BUILD.substitute(day=day)}
        for part, letter in self.PART_LETTERS.items():
            files[f"Day{day}Part{part}.hpp"] = self.SOLUTION.substitute(
                day=day, part=part, letter=letter
            )
        return files
