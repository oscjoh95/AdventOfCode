#include "solution.hpp"

#include <unordered_set>

#include "common/common.hpp"

bool valid_phrase(const std::vector<std::string>& phrase)
{
    std::unordered_set<std::string> words{};
    for (const auto& word : phrase)
    {
        if (words.contains(word)) return false;
        words.insert(word);
    }
    return true;
}

struct MyHash
{
    std::size_t operator()(const std::array<int, 26>& arr) const noexcept
    {
        std::size_t seed = 0;
        for (const int& v : arr)
        {
            seed = seed * 31 + std::hash<int>{}(v);
        }
        return seed;
    }
};

bool valid_phrase_part2(const std::vector<std::string>& phrase)
{
    std::unordered_set<std::array<int, 26>, MyHash> words{};
    for (const auto& word : phrase)
    {
        std::array<int, 26> freq{};
        for (const auto& c : word)
        {
            ++freq[c - 'a'];
        }

        if (words.contains(freq)) return false;
        words.insert(freq);
    }
    return true;
}



std::string solve_part1(std::istream& input)
{
    int count = 0;
    for (auto phrase = read_horizontal_vector<std::string>(input); !phrase.empty();
         phrase      = read_horizontal_vector<std::string>(input))
    {
        if (valid_phrase(phrase)) ++count;
    }
    return std::to_string(count);
}

std::string solve_part2(std::istream& input)
{
    int count = 0;
    for (auto phrase = read_horizontal_vector<std::string>(input); !phrase.empty();
         phrase      = read_horizontal_vector<std::string>(input))
    {
        if (valid_phrase_part2(phrase)) ++count;
    }
    return std::to_string(count);
}
