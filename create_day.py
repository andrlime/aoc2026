"""Create the files for a new day and register it with the build."""

import argparse
import re
import sys
import textwrap
from pathlib import Path

from day_templates import DayTemplates


class ScaffoldError(Exception):
    pass


class Day:
    """A puzzle day and the names derived from it."""

    FIRST: int = 1
    LAST: int = 12
    PARTS: int = (1, 2)

    def __init__(self, number: int) -> None:
        if not self.FIRST <= number <= self.LAST:
            raise ValueError(
                f"day must be between {self.FIRST} and {self.LAST}: {number}"
            )
        self.number = number
        self.name = f"day{number}"

    @classmethod
    def parse(cls, value: str) -> Day:
        try:
            return cls(int(value))
        except ValueError as error:
            raise argparse.ArgumentTypeError(str(error)) from None

    @property
    def types(self) -> list[str]:
        return [f"advent::Day{self.number}Part{part}" for part in self.PARTS]

    @property
    def includes(self) -> list[str]:
        return [
            f"#include <advent/{self.name}/Day{self.number}Part{part}.hpp>"
            for part in self.PARTS
        ]


class MainSource:
    """Registers a day's solutions in aoc_main.cc."""

    LINE_WIDTH = 80
    INCLUDE_BLOCK = re.compile(
        r"(?:^#include <advent/[^>\n]+>\n)+", re.MULTILINE
    )
    SOLUTION_LIST = re.compile(
        r"using AllSolutions =\s*advent::SolutionList<(?P<types>[^>]*)>;"
    )

    def __init__(self, path: Path) -> None:
        self.path = path

    def register(self, day: Day) -> str:
        """Return the new contents of the file without writing them."""
        source = self._add_includes(self.path.read_text(), day)
        return self._add_solutions(source, day)

    def _add_includes(self, source: str, day: Day) -> str:
        block = self.INCLUDE_BLOCK.search(source)
        if not block:
            raise ScaffoldError(f"{self.path.name}: no <advent/...> includes")

        # Case-insensitive, to match the ordering clang-format produces.
        includes = set(block[0].splitlines()) | set(day.includes)
        merged = "".join(f"{line}\n" for line in sorted(includes, key=str.lower))
        return source[: block.start()] + merged + source[block.end() :]

    def _add_solutions(self, source: str, day: Day) -> str:
        match = self.SOLUTION_LIST.search(source)
        if not match:
            raise ScaffoldError(f"{self.path.name}: AllSolutions not found")

        types = [t.strip() for t in match["types"].split(",") if t.strip()]
        joined = ", ".join(types + day.types)

        head = "using AllSolutions ="
        declaration = f"{head} advent::SolutionList<{joined}>;"
        if len(declaration) > self.LINE_WIDTH:
            wrapped = textwrap.fill(
                f"{joined}>;",
                width=self.LINE_WIDTH,
                initial_indent=" " * 4,
                subsequent_indent=" " * 4,
                break_long_words=False,
            )
            declaration = f"{head} advent::SolutionList<\n{wrapped}"

        return source[: match.start()] + declaration + source[match.end() :]


class BuildFile:
    """Adds a day's library to the dependencies of the aoc binary."""

    AOC_DEPS = re.compile(
        r'(?P<head>name = "aoc",.*?deps = \[)(?P<deps>[^\]]*)\]', re.DOTALL
    )

    def __init__(self, path: Path) -> None:
        self.path = path

    def register(self, day: Day) -> str:
        """Return the new contents of the file without writing them."""
        source = self.path.read_text()
        match = self.AOC_DEPS.search(source)
        if not match:
            raise ScaffoldError(f'{self.path.name}: no deps for target "aoc"')

        deps = re.findall(r'"[^"]*"', match["deps"])
        label = f'"//advent/{day.name}"'
        if label not in deps:
            deps.append(label)

        # One label per line, as buildifier would lay it out.
        items = "".join(f"        {dep},\n" for dep in deps)
        updated = f"{match['head']}\n{items}    ]"
        return source[: match.start()] + updated + source[match.end() :]


class TestsBuildFile:
    """Adds a day's test target to tests/BUILD.bazel."""

    def __init__(self, path: Path, templates: DayTemplates) -> None:
        self.path = path
        self.templates = templates

    def register(self, day: Day) -> str:
        """Return the new contents of the file without writing them."""
        source = self.path.read_text()
        if f'name = "{day.name}_test"' in source:
            return source
        return source.rstrip("\n") + "\n" + self.templates.render_test_target(
            day.number
        )


class Scaffolder:
    INPUT_NAMES = ("small.txt", "large.txt")

    def __init__(self, root: Path) -> None:
        self.root = root
        self.templates = DayTemplates()
        self.main_source = MainSource(root / "aoc_main.cc")
        self.build_file = BuildFile(root / "BUILD.bazel")
        self.tests_dir = root / "tests"
        self.tests_build_file = TestsBuildFile(
            self.tests_dir / "BUILD.bazel", self.templates
        )

    def create(self, day: Day) -> list[Path]:
        """Create the day and return the written paths, relative to the root."""
        writes = self._plan(day)
        for path, contents in writes.items():
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(contents)
        return [path.relative_to(self.root) for path in writes]

    def _plan(self, day: Day) -> dict[Path, str]:
        """Render everything up front, so a parse failure writes nothing."""
        day_dir = self.root / "advent" / day.name
        if day_dir.exists():
            raise ScaffoldError(
                f"{day_dir.relative_to(self.root)} already exists"
            )

        writes = {
            day_dir / name: contents
            for name, contents in self.templates.render(day.number).items()
        }
        writes[self.main_source.path] = self.main_source.register(day)
        writes[self.build_file.path] = self.build_file.register(day)
        writes[self.tests_dir / f"{day.name}_test.cc"] = (
            self.templates.render_test_source(day.number)
        )
        writes[self.tests_build_file.path] = self.tests_build_file.register(day)

        # Never clobber puzzle inputs that have already been downloaded.
        for name in self.INPUT_NAMES:
            path = self.root / "inputs" / day.name / name
            if not path.exists():
                writes[path] = ""

        return writes


class Cli:
    def __init__(self) -> None:
        self.parser = argparse.ArgumentParser(description="Scaffold a new day.")
        self.parser.add_argument("day", type=Day.parse, help="day number")

    def run(self) -> int:
        day = self.parser.parse_args().day
        scaffolder = Scaffolder(Path(__file__).resolve().parent)

        try:
            written = scaffolder.create(day)
        except (ScaffoldError, OSError) as error:
            print(f"create_day: {error}", file=sys.stderr)
            return 1

        for path in written:
            print(path)
        return 0


if __name__ == "__main__":
    sys.exit(Cli().run())
