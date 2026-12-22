#include "solution.hpp"

#include "common/common.hpp"

template <typename F>
int execute(std::vector<int>& program, F&& change_func)
{
    int jumps = 0;
    int curr  = 0;
    while (curr >= 0 && curr < program.size())
    {
        const int offset = program[curr];
        std::invoke(std::forward<F>(change_func), program[curr]);
        curr += offset;
        ++jumps;
    }
    return jumps;
}
std::string solve_part1(std::istream& input)
{
    auto program = read_vertical_vector<int>(input);

    const int jumps = execute(program, [](int& x) { ++x; });

    return std::to_string(jumps);
}

std::string solve_part2(std::istream& input)
{
    auto program = read_vertical_vector<int>(input);

    const int jumps = execute(program, [](int& x) {
        if (x >= 3)
            --x;
        else
            ++x;
    });

    return std::to_string(jumps);
}
