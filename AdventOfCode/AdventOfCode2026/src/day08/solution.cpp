#include "solution.hpp"

#include "common/common.hpp"

/*
 * char at pos n expands to
 */
char get_char_at_pos(std::size_t pos, std::string_view seed)
{
    // Calculate number of steps required
    auto curr_size = seed.size();
    int  steps     = 0;
    while ((curr_size += steps) <= pos)
    {
        ++steps;
    }

    std::size_t curr_idx = pos;
    while (curr_idx >= seed.size())
    {
        // std::cout << curr_size << " "<<  curr_idx << " " << steps << std::endl;
        if (curr_idx >= curr_size - steps) curr_idx = (steps - 1) + (curr_size - curr_idx - 1);
        curr_size -= steps;
        --steps;
    }
    // std::cout << curr_size << " "<<  curr_idx << " " << steps << std::endl;
    return seed[curr_idx];
}

std::string solve_part1(std::istream& input)
{
    const std::string seed           = splitString<std::string>(read_line(input)).back();
    const int         password_start = std::stoi(splitString<std::string>(read_line(input)).back());
    const int password_length        = std::stoi(splitString<std::string>(read_line(input)).back());

    std::string password = "";
    for (int i = 0; i < password_length; ++i)
    {
        // -1 because we want index as input and not position
        password += get_char_at_pos(password_start + i - 1, seed);
    }
    return password;
}

std::string solve_part2(std::istream& input)
{
    const std::string seed = splitString<std::string>(read_line(input)).back();
    const long long         password_start =
        std::stoll(splitString<std::string>(read_line(input)).back()) + 100000000000000;
    const int password_length = std::stoi(splitString<std::string>(read_line(input)).back());

    std::string password = "";
    for (int i = 0; i < password_length; ++i)
    {
        // -1 because we want index as input and not position
        password += get_char_at_pos(password_start + i - 1, seed);
    }
    return password;
}
