#include "solution.hpp"

#include <optional>
#include <unordered_set>
#include <deque>

#include "common/common.hpp"
struct Instruction
{
    enum class InstructionType
    {
        Append,
        Multiply,
        Divide,
        Replace,
        ReplaceOct,
        Remove
    };

    InstructionType    type;
    std::optional<int> A;
    std::optional<int> B;
};

std::vector<Instruction> parse_instructions(std::istream& input)
{
    std::vector<Instruction> instructions;
    for (const auto& inst : read_horizontal_vector<std::string>(input))
    {
        switch (inst[1])
        {
            case '*':
                instructions.emplace_back(
                    Instruction::InstructionType::Multiply, inst[2] - '0', std::nullopt);
                break;
            case '/':
                instructions.emplace_back(
                    Instruction::InstructionType::Divide, inst[2] - '0', std::nullopt);
                break;
            case 'o':
                instructions.emplace_back(
                    Instruction::InstructionType::ReplaceOct, std::nullopt, std::nullopt);
                break;
            case 'b':
                instructions.emplace_back(
                    Instruction::InstructionType::Remove, std::nullopt, std::nullopt);
                break;
            default:
                if (inst[2] == ']')
                {
                    instructions.emplace_back(
                        Instruction::InstructionType::Append, inst[1] - '0', std::nullopt);
                }
                else
                {
                    instructions.emplace_back(
                        Instruction::InstructionType::Replace, inst[1] - '0', inst[4] - '0');
                }
                break;
        }
    }
    return instructions;
}

int execute(int curr, const Instruction& instr)
{
    switch (instr.type)
    {
        case Instruction::InstructionType::Append:
            if (curr == 0)
                return *instr.A;
            else
                return curr * 10 + *instr.A;
        case Instruction::InstructionType::Multiply:
            return curr * *instr.A;
        case Instruction::InstructionType::Divide:
            return curr / *instr.A;
        case Instruction::InstructionType::Replace:
        {
            auto temp = std::to_string(curr);
            std::ranges::replace(temp, '0' + *instr.A, '0' + *instr.B);
            return std::stoi(temp);
        }
        case Instruction::InstructionType::ReplaceOct:
        {
            int out   = 0;
            int place = 1;
            while (curr > 0)
            {
                out += (curr % 8) * place;
                curr /= 8;
                place *= 10;
            }
            return out;
        }
        case Instruction::InstructionType::Remove:
            return curr / 10;
    }
    return 0;
}

int execute(const std::vector<Instruction>& instructions)
{
    int result = 0;
    for (const auto& instr : instructions)
    {
        result = execute(result, instr);
    }
    return result;
}

std::string solve_part1(std::istream& input)
{
    auto instructions = parse_instructions(input);

    std::unordered_set<int> results;

    for (int i = 0; i < 3; ++i)
    {
        Perm p(3, static_cast<int>(instructions.size()));
        while (p.inc())
        {
            std::vector<Instruction> insts;
            for (const auto& idx : p.getV())
                insts.push_back(instructions[idx]);
            results.insert(execute(insts));
        }
    }
    int res = 0;
    for (const auto& r : results)
        res += r;
    return std::to_string(res);
}

std::string solve_part2(std::istream& input)
{
    const auto instructions = parse_instructions(input);

    std::unordered_set<int> seen_numbers;
    std::deque<int> q{0};

    while (!q.empty())
    {
        auto curr = q.front();
        q.pop_front();

        for (const auto& inst : instructions)
        {
            auto res = execute(curr, inst);
            if (res < 10000 && seen_numbers.insert(res).second)
            {
                q.push_back(res);
            }
        }
    }

    int result = 0;
    for (const auto& r : seen_numbers)
        result += r;
    return std::to_string(result);
}
