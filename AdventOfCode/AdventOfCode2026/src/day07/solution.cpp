#include "solution.hpp"

#include <cassert>
#include <optional>
#include <unordered_set>

#include "common/common.hpp"
using LocationMap = std::unordered_map<std::string, Coord>;

struct Instruction
{
    enum class Type
    {
        Abs,
        Rel,
        Mid
    };
    std::string                id;
    Type                       type;
    std::optional<Coord>       coord;
    std::optional<std::string> rel_id_1;
    std::optional<std::string> rel_id_2;
};

Coord parse_coord(const std::string& s)
{
    const auto coord = splitString<int>(s, ',');
    return {coord[0], coord[1]};
}

std::deque<Instruction> parse_instructions(std::istream& is)
{
    std::deque<Instruction> instructions;
    for (auto line = read_line(is); !line.empty(); line = read_line(is))
    {
        auto        words = splitString<std::string>(line);
        Instruction instruction;
        instruction.id = words[0];
        if (words[2] == "at")
        {
            instruction.type  = Instruction::Type::Abs;
            instruction.coord = parse_coord(words[3]);
        }
        else if (words[2] == "between")
        {
            instruction.type     = Instruction::Type::Mid;
            instruction.rel_id_1 = words[3];
            instruction.rel_id_2 = words[5];
        }
        else
        {
            instruction.type     = Instruction::Type::Rel;
            instruction.coord    = parse_coord(words[2]);
            instruction.rel_id_1 = words[4];
        }
        instructions.push_back(std::move(instruction));
    }
    return instructions;
}

void execute_instruction(LocationMap& location_map, const Instruction& instruction)
{
    switch (instruction.type)
    {
        case Instruction::Type::Abs:
            location_map[instruction.id] = *instruction.coord;
            return;
        case Instruction::Type::Rel:
            if (auto it = location_map.find(*instruction.rel_id_1); it != location_map.end())
            {
                location_map[instruction.id] = it->second + *instruction.coord;
                return;
            }
            if (auto it = location_map.find(instruction.id); it != location_map.end())
            {
                location_map[*instruction.rel_id_1] = it->second - *instruction.coord;
                return;
            }
            return;
        case Instruction::Type::Mid:
        {
            auto it1 = location_map.find(*instruction.rel_id_1);
            auto it2 = location_map.find(*instruction.rel_id_2);
            auto it3 = location_map.find(instruction.id);
            if (it1 != location_map.end() && it2 != location_map.end())
            {
                location_map[instruction.id] = (it1->second + it2->second) / 2;
                return;
            }
            if (it2 != location_map.end() && it3 != location_map.end())
            {
                const auto offset                   = it2->second - it3->second;
                location_map[*instruction.rel_id_1] = it3->second - offset;
                return;
            }
            if (it1 != location_map.end() && it3 != location_map.end())
            {
                const auto offset                   = it1->second - it3->second;
                location_map[*instruction.rel_id_2] = it3->second - offset;
                return;
            }

            return;
        }
        default:
            return;
    }
}

Coord find(std::deque<Instruction>& instructions, const std::string& id)
{
    LocationMap known_locations;
    while (!known_locations.contains(id))
    {
        execute_instruction(known_locations, instructions.front());
        // Requeue instruction as there could be more information to extract
        instructions.push_back(instructions.front());
        instructions.pop_front();
    }
    return known_locations[id];
}

std::string solve_part1(std::istream& input)
{
    auto instructions = parse_instructions(input);

    return find(instructions, "SHOVEL").to_string();
}

//-----------------------

std::unordered_map<std::string, std::size_t> collect_ids(
    const std::deque<Instruction>& instructions)
{
    std::unordered_map<std::string, std::size_t> ids;
    for (const auto& instr : instructions)
    {
        if (!ids.contains(instr.id)) ids.emplace(instr.id, ids.size());
        switch (instr.type)
        {
            case Instruction::Type::Mid:
                ids.emplace(*instr.rel_id_2, ids.size());
            case Instruction::Type::Rel:
                ids.emplace(*instr.rel_id_1, ids.size());
                break;
            default:
                break;
        }
    }
    return ids;
}

struct System
{
    Matrix<double> coefficients;
    Matrix<double> constants; // x and y constant, one row each
};

System construct_systems(
    const std::deque<Instruction>&                      instructions,
    const std::unordered_map<std::string, std::size_t>& ids)
{
    Matrix<double>      coefficients;
    Matrix<double> constants;
    constants.push_back({}); // x row
    constants.push_back({}); // y row

    for (const auto& instruction : instructions)
    {
        switch (instruction.type)
        {
            case Instruction::Type::Abs:
            {
                const auto          id1 = ids.at(instruction.id);
                std::vector<double> row(ids.size(), 0);
                row[id1] = 1;
                coefficients.emplace_back(std::move(row));
                constants[0].emplace_back(instruction.coord->i);
                constants[1].emplace_back(instruction.coord->j);
                break;
            }
            case Instruction::Type::Rel:
            {
                const auto          id1 = ids.at(instruction.id);
                const auto          id2 = ids.at(*instruction.rel_id_1);
                std::vector<double> row(ids.size(), 0);
                row[id1] = 1;
                row[id2] = -1;
                coefficients.emplace_back(std::move(row));
                constants[0].emplace_back(instruction.coord->i);
                constants[1].emplace_back(instruction.coord->j);
                break;
            }
            case Instruction::Type::Mid:
            {
                const auto          m = ids.at(instruction.id);
                const auto          a = ids.at(*instruction.rel_id_1);
                const auto          b = ids.at(*instruction.rel_id_2);
                std::vector<double> row(ids.size(), 0);
                row[a] = 0.5;
                row[b] = 0.5;
                row[m] = -1;
                coefficients.emplace_back(std::move(row));
                constants[0].emplace_back(0);
                constants[1].emplace_back(0);
                break;
            }
        }
    }
    return {std::move(coefficients), std::move(constants)};
}

std::string solve_part2(std::istream& input)
{
    auto       instructions = parse_instructions(input);
    const auto ids          = collect_ids(instructions);
    const auto sys = construct_systems(instructions, ids);
    const auto sol_x = solve_linear_system(sys.coefficients, sys.constants[0]);
    const auto sol_y = solve_linear_system(sys.coefficients, sys.constants[1]);
    return std::to_string(static_cast<int>(sol_x.solution[ids.at("X")])) + "," + std::to_string(static_cast<int>(sol_y.solution[ids.at("X")])) ;
}
