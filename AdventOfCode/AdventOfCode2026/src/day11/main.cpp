#include "solution.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>

int main()
{
    const auto path =
        std::filesystem::path(AOC_PROJECT_ROOT) /
        "inputs" / "day11.txt";

    std::ifstream input(path);

    if (!input)
    {
        std::cerr << "Failed to open: " << path << '\n';
        return 1;
    }

    std::cout << "Part 1: " << solve_part1(input) << '\n';

    input.clear();
    input.seekg(0);

    std::cout << "Part 2: " << solve_part2(input) << '\n';
}
