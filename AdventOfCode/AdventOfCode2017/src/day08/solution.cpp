#include "solution.hpp"

#include <ranges>

#include "common/common.hpp"

struct Instruction
{
    std::function<int()>  op;
    std::function<bool()> cond;
};

std::unordered_map<std::string, int> registers;
int                                  largest_value = 0;

std::deque<Instruction> parse_instructions(std::istream& in)
{
    std::deque<Instruction> instructions;
    for (auto line = read_line(in); !line.empty(); line = read_line(in))
    {
        const auto& words = splitString<std::string>(line, ' ');
        Instruction instr;
        if (words[1] == "inc")
        {
            instr.op = [reg = words[0], val = std::stoi(words[2])] {
                return registers[reg] += val;
            };
        }
        else if (words[1] == "dec")
        {
            instr.op = [reg = words[0], val = std::stoi(words[2])] {
                return registers[reg] -= val;
            };
        }

        if (words[5] == "==")
        {
            instr.cond = [reg = words[4], val = std::stoi(words[6])] {
                return registers[reg] == val;
            };
        }
        else if (words[5] == "!=")
        {
            instr.cond = [reg = words[4], val = std::stoi(words[6])] {
                return registers[reg] != val;
            };
        }
        else if (words[5] == "<=")
        {
            instr.cond = [reg = words[4], val = std::stoi(words[6])] {
                return registers[reg] <= val;
            };
        }
        else if (words[5] == ">=")
        {
            instr.cond = [reg = words[4], val = std::stoi(words[6])] {
                return registers[reg] >= val;
            };
        }
        else if (words[5] == ">")
        {
            instr.cond = [reg = words[4], val = std::stoi(words[6])] {
                return registers[reg] > val;
            };
        }
        else if (words[5] == "<")
        {
            instr.cond = [reg = words[4], val = std::stoi(words[6])] {
                return registers[reg] < val;
            };
        }
        instructions.emplace_back(std::move(instr));
    }
    return instructions;
}

void execute(std::deque<Instruction>& instructions)
{
    while (!instructions.empty())
    {
        const auto instr = std::move(instructions.front());
        instructions.pop_front();

        if (instr.cond()) largest_value = std::max(instr.op(), largest_value);
    }
}

std::string solve_part1(std::istream& input)
{
    auto instructions = parse_instructions(input);

    execute(instructions);

    return std::to_string(*std::max_element(
        std::ranges::views::values(registers).begin(),
        std::ranges::views::values(registers).end()));
}

std::string solve_part2(std::istream& input)
{
    return std::to_string(largest_value);
}
