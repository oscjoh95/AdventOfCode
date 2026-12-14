#include "solution.hpp"

#include <array>
#include <unordered_map>

#include "common/common.hpp"

const std::unordered_map<char, int> color_to_idx =
    {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
constexpr std::array<std::array<int, 6>, 6> step_map()
{
    std::array<std::array<int, 6>, 6> map = {};
    for (int i = 0; i < 6; ++i)
    {
        for (int j = 0; j < 6; ++j)
        {
            map[i][(i + 1 + j) % 6] = j + 1;
        }
    }
    return map;
}

std::string solve_part1(std::istream& input)
{
    constexpr std::array<std::array<int, 6>, 6> map = step_map();

    char       last_wp = 'r';
    const auto program = read_line(input);
    int        steps   = 0;
    for (const auto& wp : program)
    {
        steps += map[color_to_idx.at(last_wp)][color_to_idx.at(wp)];
        last_wp = wp;
    }
    return std::to_string(steps);
}

std::string solve_part2(std::istream& input)
{
    constexpr std::array<std::array<int, 6>, 6> map     = step_map();
    std::unordered_map<char, int>               counts  = {};
    const auto                                  program = read_line(input);
    for (const auto& wp : program)
        ++counts[wp];

    int  steps   = 0;
    char last_wp = 'r';
    // Go through the wps in reverse order
    for (const auto& wp : {'r', 'v', 'b', 'g', 'y', 'o'})
    {
        if (counts[wp] > 0)
        {
            steps += map[color_to_idx.at(last_wp)][color_to_idx.at(wp)];
            steps += 6 * (counts[wp] - 1);
            last_wp = wp;
        }
    }
    return std::to_string(steps);
}
