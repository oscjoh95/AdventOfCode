#include "solution.hpp"

#include <optional>

#include "common/common.hpp"

struct Instruction
{
    enum class Op
    {
        Add,
        Subtract
    };

    Op                                        op;
    long long                                 value;
    std::optional<std::pair<bool, long long>> condition;
};

std::vector<Instruction> parse_instructions(std::istream& input)
{
    std::vector<Instruction> instructions;
    for (auto line = read_line(input); !line.empty(); line = read_line(input))
    {
        Instruction instr;
        auto        parts = splitString<std::string>(line);
        if (parts[3] == "+")
        {
            instr.op    = Instruction::Op::Add;
            instr.value = stoll(parts[4]);
        }
        if (parts[3] == "-")
        {
            instr.op    = Instruction::Op::Subtract;
            instr.value = stoll(parts[2]);
        }
        if (parts.size() > 5)
        {
            if (parts[7] == "<")
            {
                instr.condition = {true, stoll(parts[8])};
            }
            if (parts[7] == ">")
            {
                instr.condition = {false, stoll(parts[8])};
            }
        }
        else
        {
            instr.condition = std::nullopt;
        }
        instructions.emplace_back(std::move(instr));
    }
    return instructions;
}

void execute_instructions(std::vector<Instruction>& instructions, long long& acc)
{
    for (const auto& instr : instructions)
    {
        bool execute = true;

        if (instr.condition)
        {
            const auto [less_than, threshold] = *instr.condition;
            execute                           = less_than ? acc < threshold : acc > threshold;
        }

        if (!execute) continue;

        if (instr.op == Instruction::Op::Add)
        {
            acc += instr.value;
        }
        else
        {
            acc = instr.value - acc;
        }
    }
}

std::string solve_part1(std::istream& input)
{
    auto      instructions = parse_instructions(input);
    long long acc          = 2026;
    execute_instructions(instructions, acc);
    return std::to_string(acc);
}
#include <limits>
constexpr auto MIN = std::numeric_limits<long long>::lowest();
constexpr auto MAX = std::numeric_limits<long long>::max();

struct Interval
{
    long long start;
    long long end;
};

Interval do_reflection(const Interval& interval, long long value)
{
    return {value - interval.end, value - interval.start};
}

Interval do_translate(const Interval& interval, long long value)
{
    return {interval.start + value, interval.end + value};
}

std::vector<Interval> merge_intervals(std::vector<Interval>& intervals)
{
    std::ranges::sort(
        intervals, [](const Interval& a, const Interval& b) { return a.start < b.start; });
    std::vector<Interval> merged_intervals;
    for (std::size_t i = 0; i < intervals.size(); ++i)
    {
        if (merged_intervals.empty())
        {
            merged_intervals.emplace_back(intervals[i]);
            continue;
        }

        if (intervals[i].start > merged_intervals.back().end + 1)
        {
            merged_intervals.emplace_back(intervals[i]);
            continue;
        }

        merged_intervals.back().end = std::max(intervals[i].end, merged_intervals.back().end);
    }
    return merged_intervals;
}

std::optional<Interval> intersection(const Interval& interval1, const Interval& interval2)
{
    Interval result{
        std::max(interval1.start, interval2.start), std::min(interval1.end, interval2.end)};
    return result.end < result.start ? std::nullopt : std::optional(result);
}

std::vector<Interval> reverse_instruction(
    const Instruction&           instruction,
    const std::vector<Interval>& intervals)
{
    std::vector<Interval> new_intervals;

    for (const auto& interval : intervals)
    {
        auto new_interval = interval;

        switch (instruction.op)
        {
            case Instruction::Op::Add:
                new_interval = do_translate(new_interval, -instruction.value);
                break;
            case Instruction::Op::Subtract:
                new_interval = do_reflection(new_interval, instruction.value);
                break;
        }

        if (!instruction.condition)
        {
            new_intervals.emplace_back(std::move(new_interval));
            continue;
        }

        if (instruction.condition->first)
        {
            // <
            // Executed
            if (const auto ex_branch =
                    intersection(new_interval, {MIN, instruction.condition->second - 1}))
                new_intervals.emplace_back(std::move(*ex_branch));
            // Not executed
            if (const auto nex_branch =
                    intersection(interval, {instruction.condition->second, MAX}))
                new_intervals.emplace_back(std::move(*nex_branch));
        }
        else
        {
            // >
            // Executed
            if (const auto ex_branch =
                    intersection(new_interval, {instruction.condition->second + 1, MAX}))
                new_intervals.emplace_back(std::move(*ex_branch));
            // Not executed
            if (const auto nex_branch =
                    intersection(interval, {MIN, instruction.condition->second}))
                new_intervals.emplace_back(std::move(*nex_branch));
        }
    }
    return new_intervals;
}

std::vector<Interval> find_intervals(const std::vector<Instruction>& instructions, Interval initial)
{
    std::vector<Interval> intervals = {initial};
    for (auto it = instructions.rbegin(); it != instructions.rend(); ++it)
    {
        intervals = reverse_instruction(*it, intervals);
        intervals = merge_intervals(intervals);
    }
    return intervals;
}

std::size_t count_intervals(const std::vector<Interval>& intervals)
{
    std::size_t res = 0;
    for (const auto& interval : intervals)
    {
        res += interval.end - interval.start + 1;
    }
    return res;
}

std::string solve_part2(std::istream& input)
{
    auto     instructions = parse_instructions(input);
    Interval interval{2026, 2026};

    auto intervals = find_intervals(instructions, interval);

    return std::to_string(count_intervals(intervals));
}
