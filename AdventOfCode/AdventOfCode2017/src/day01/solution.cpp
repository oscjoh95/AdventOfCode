#include "solution.hpp"

#include "common/common.hpp"

std::string solve_part1(std::istream& input)
{
    const auto line = read_line(input);

    int res = 0;
    for (int i = 0; i < line.length(); ++i)
    {
        if (line[i] == line[(i + 1) % line.size()]) res += line[i] - '0';
    }
    return std::to_string(res);
}

std::string solve_part2(std::istream& input)
{
    const auto line = read_line(input);

    int res = 0;
    for (int i = 0; i < line.length(); ++i)
    {
        if (line[i] == line[(i + (line.size() / 2)) % line.size()]) res += line[i] - '0';
    }
    return std::to_string(res);
}
