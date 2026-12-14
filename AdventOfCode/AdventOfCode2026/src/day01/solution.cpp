#include "solution.hpp"

#include "common/common.hpp"

std::vector<std::pair<int, int>> get_sorted_vector(std::istream& input)
{
    std::unordered_map<int, int> counts;
    for (const auto& id : read_vertical_vector<int>(input))
        counts[id] += 1;
    std::vector<std::pair<int, int>> sort_vector;
    for (const auto& [id, count] : counts)
        sort_vector.emplace_back(count, id);
    std::ranges::sort(sort_vector.begin(), sort_vector.end());
    return sort_vector;
}

std::string solve_part1(std::istream& input)
{
    auto sort_vector = get_sorted_vector(input);
    int res = 1;
    for (int i = 1; i < 4; ++i)
    {
        res *= sort_vector[sort_vector.size() - i].second;
    }
    return std::to_string(res);
}

std::string solve_part2(std::istream& input)
{
    auto sort_vector = get_sorted_vector(input);
    int res = 1;
    for (int i = 0; i < 3; ++i)
    {
        res *= sort_vector[i].second;
    }
    return std::to_string(res);
}
