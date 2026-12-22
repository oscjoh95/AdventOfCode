#include "solution.hpp"
#include "../common/test_cases.hpp"

#include <gtest/gtest.h>
#include <filesystem>
#include <sstream>

using aoc::TestCase;

GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST(day01Part1Test);
GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST(day01Part2Test);

class day06Part1Test : public testing::TestWithParam<TestCase>
{
};

TEST_P(day06Part1Test, SolvesCorrectly)
{
    const auto& test = GetParam();
    std::istringstream input(test.input);

    EXPECT_EQ(solve_part1(input), test.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Examples,
    day06Part1Test,
    testing::ValuesIn(aoc::load_test_cases(
        std::filesystem::path(AOC_PROJECT_ROOT) /
        "examples" / "day06" / "part1.txt")),
    aoc::test_name
);

class day06Part2Test : public testing::TestWithParam<TestCase>
{
};

TEST_P(day06Part2Test, SolvesCorrectly)
{
    const auto& test = GetParam();
    std::istringstream input(test.input);

    EXPECT_EQ(solve_part2(input), test.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Examples,
    day06Part2Test,
    testing::ValuesIn(aoc::load_test_cases(
        std::filesystem::path(AOC_PROJECT_ROOT) /
        "examples" / "day06" / "part2.txt")),
    aoc::test_name
);
