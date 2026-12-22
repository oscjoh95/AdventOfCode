#include "solution.hpp"

#include "common/common.hpp"

std::string solve_part1(std::istream& input)
{
    int res = 0;
    for (std::vector<int> vec = read_horizontal_vector<int>(input); !vec.empty();
         vec                  = read_horizontal_vector<int>(input))
    {
        std::ranges::sort(vec);
        res += vec.back() - vec.front();
    }
    return std::to_string(res);
}

int get_evenly_divisible_res(const std::vector<int>& vec)
{
    for (int i = 0; i < vec.size(); ++i)
    {
        for (int j = i + 1; j < vec.size(); ++j)
        {
            if (vec[i] % vec[j] == 0)
                return vec[i] / vec[j];
            if (vec[j] % vec[i] == 0)
                return vec[j] / vec[i];
        }
    }
    return 0;
}

std::string solve_part2(std::istream& input)
{
    int res = 0;
    for (std::vector<int> vec = read_horizontal_vector<int>(input); !vec.empty();
         vec                  = read_horizontal_vector<int>(input))
    {
        res += get_evenly_divisible_res(vec);
    }
    return std::to_string(res);
}
