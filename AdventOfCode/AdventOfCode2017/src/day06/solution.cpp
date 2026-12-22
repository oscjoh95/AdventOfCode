#include "solution.hpp"

#include <unordered_set>

#include "common/common.hpp"


struct MyHash
{
    std::size_t operator()(const std::vector<int>& vec) const noexcept
    {
        std::size_t seed = 0;
        for (const int& v : vec)
        {
            seed = seed * 31 + std::hash<int>{}(v);
        }
        return seed;
    }
};

void redistribute(std::vector<int>& vec)
{
    // find lowest idx
    int largest = -INT_MAX;
    int largest_idx = 0;
    for (int i = 0; i < vec.size(); ++i)
    {
        if (vec[i] > largest)
        {
            largest = vec[i];
            largest_idx = i;
        }
    }

    int blocks = largest;
    int curr_idx = largest_idx;
    vec[curr_idx] = 0;
    while (blocks > 0)
    {
        curr_idx = (curr_idx + 1) % vec.size();
        vec[curr_idx] += 1;
        --blocks;
    }
}

std::string solve_part1(std::istream& input)
{
    auto mem = read_horizontal_vector<int>(input);
    std::unordered_set<std::vector<int>, MyHash> seen_configurations;
    int shuffles = 0;
    while (seen_configurations.insert(mem).second)
    {
        redistribute(mem);
        ++shuffles;
    }

    return std::to_string(shuffles);
}


std::string solve_part2(std::istream& input)
{
    auto mem = read_horizontal_vector<int>(input);
    std::unordered_map<std::vector<int>, int, MyHash> seen_configurations;
    int shuffles = 0;
    while (seen_configurations.insert({mem, shuffles}).second)
    {
        redistribute(mem);
        ++shuffles;
    }

    return std::to_string(shuffles - seen_configurations.at(mem));
}
