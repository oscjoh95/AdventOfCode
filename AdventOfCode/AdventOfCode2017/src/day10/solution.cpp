#include "solution.hpp"

#include "common/common.hpp"

void reverse(std::vector<int>& list, int from, int length)
{
    auto to = from + length - 1;
    const auto steps = length/2;
    from = from % list.size();
    to   = to % list.size();
    for (int i = 0; i < steps; ++i)
    {
        std::swap(list[from], list[to]);
        from = (from + 1) % list.size();
        to   = (to - 1 + list.size()) % list.size();
    }
}
void do_algorithm(std::vector<int>& list, const std::vector<int>& lengths)
{
    int skip_length = 0;
    int curr_pos = 0;
    for (const auto& length : lengths)
    {
        reverse(list, curr_pos, length);
        curr_pos += length + skip_length;
        skip_length += 1;
    }
}

constexpr int list_size = 256;
std::string solve_part1(std::istream& input)
{
    auto lengths = splitString<int>(read_line(input), ',');
    std::vector<int> list;
    for (std::size_t i = 0; i < list_size; ++i)
        list.push_back(i);
    do_algorithm(list, lengths);

    return std::to_string(list[0]*list[1]);
}

std::string solve_part2(std::istream& input)
{
    return "0";
}
