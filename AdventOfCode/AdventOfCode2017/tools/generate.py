from pathlib import Path
import argparse

ROOT = Path(__file__).resolve().parent.parent


def create_file(path: Path, content: str = ""):
    path.parent.mkdir(parents=True, exist_ok=True)

    if not path.exists():
        path.write_text(content, encoding="utf-8")
        print(f"Created {path.relative_to(ROOT)}")
    else:
        print(f"Exists:  {path.relative_to(ROOT)}")


def generate_day(n: int):
    if not 1 <= n <= 25:
        raise ValueError("Day must be between 1 and 25")

    day = f"day{n:02d}"

    src = ROOT / "src" / day
    examples = ROOT / "examples" / day

    create_file(
        src / "solution.hpp",
        """\
#pragma once

#include <istream>
#include <string>

std::string solve_part1(std::istream& input);
std::string solve_part2(std::istream& input);
"""
    )

    create_file(
        src / "solution.cpp",
        """\
#include "solution.hpp"
#include "common/common.hpp"

std::string solve_part1(std::istream& input)
{
    return "0";
}

std::string solve_part2(std::istream& input)
{
    return "0";
}
"""
    )

    create_file(
        src / "main.cpp",
        f"""\
#include "solution.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>

int main()
{{
    const auto path =
        std::filesystem::path(AOC_PROJECT_ROOT) /
        "inputs" / "{day}.txt";

    std::ifstream input(path);

    if (!input)
    {{
        std::cerr << "Failed to open: " << path << '\\n';
        return 1;
    }}

    std::cout << "Part 1: " << solve_part1(input) << '\\n';

    input.clear();
    input.seekg(0);

    std::cout << "Part 2: " << solve_part2(input) << '\\n';
}}
"""
    )

    create_file(
        src / "tests.cpp",
        f"""\
#include "solution.hpp"
#include "../common/test_cases.hpp"

#include <gtest/gtest.h>
#include <filesystem>
#include <sstream>

using aoc::TestCase;

GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST(day01Part1Test);
GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST(day01Part2Test);

class {day}Part1Test : public testing::TestWithParam<TestCase>
{{
}};

TEST_P({day}Part1Test, SolvesCorrectly)
{{
    const auto& test = GetParam();
    std::istringstream input(test.input);

    EXPECT_EQ(solve_part1(input), test.expected);
}}

INSTANTIATE_TEST_SUITE_P(
    Examples,
    {day}Part1Test,
    testing::ValuesIn(aoc::load_test_cases(
        std::filesystem::path(AOC_PROJECT_ROOT) /
        "examples" / "{day}" / "part1.txt")),
    aoc::test_name
);

class {day}Part2Test : public testing::TestWithParam<TestCase>
{{
}};

TEST_P({day}Part2Test, SolvesCorrectly)
{{
    const auto& test = GetParam();
    std::istringstream input(test.input);

    EXPECT_EQ(solve_part2(input), test.expected);
}}

INSTANTIATE_TEST_SUITE_P(
    Examples,
    {day}Part2Test,
    testing::ValuesIn(aoc::load_test_cases(
        std::filesystem::path(AOC_PROJECT_ROOT) /
        "examples" / "{day}" / "part2.txt")),
    aoc::test_name
);
"""
    )

    create_file(ROOT / "inputs" / f"{day}.txt")
    create_file(examples / "part1.txt",
"""# name: OfficialExample1
# expected: 0
0
---
                """)
    create_file(examples / "part2.txt",
"""# name: OfficialExample1
# expected: 0
0
---
                """)

    print(f"\nSuccessfully generated {day}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        description="Generate Advent of Code day boilerplate"
    )
    parser.add_argument("day", type=int, help="Day number (1-25)")

    args = parser.parse_args()
    generate_day(args.day)
