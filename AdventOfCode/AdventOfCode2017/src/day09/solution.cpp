#include "solution.hpp"

#include "common/common.hpp"

std::size_t skip_garbage(std::string_view str, std::size_t& curr)
{
    ++curr; // Initial '<'
    std::size_t score = 0;
    while (curr < str.size())
    {
        if (str[curr] == '!')
        {
            ++curr;
            ++curr;
        }
        else if (str[curr] == '>')
        {
            ++curr;
            return score;
        } else
        {
            ++score;
            ++curr;
        }
    }
    return score;
}

// Returns {group score, garbage count}
std::pair<std::size_t, std::size_t> parse_groups_impl(std::string_view str, std::size_t& curr, std::size_t level)
{
    std::pair<std::size_t, std::size_t> result = {level, 0};
    while (curr < str.size())
    {
        if (str[curr] == '{')
        {
            ++curr;
            const auto temp = parse_groups_impl(str, curr, level + 1);
            result.first += temp.first;
            result.second += temp.second;
        }
        else if (str[curr] == '}')
        {
            ++curr;
            return result;
        }
        else if (str[curr] == '<')
        {
            result.second += skip_garbage(str, curr);
        }
        else
        {
            ++curr;
        }
    }
    return result;
}

std::pair<std::size_t, std::size_t> parse_groups(std::string_view str)
{
    std::size_t curr = 0;
    return parse_groups_impl(str, curr, 0);
}

std::string solve_part1(std::istream& input)
{
    const auto stream = read_line(input);

    return std::to_string(parse_groups(stream).first);
}

std::string solve_part2(std::istream& input)
{
    const auto stream = read_line(input);

    return std::to_string(parse_groups(stream).second);
}
