#include "solution.hpp"

#include <cmath>
#include <unordered_map>

#include "common/common.hpp"

int find_loop(int i)
{
    int n = 1;
    while (n * n < i)
        n += 2;
    return n / 2;
}

std::string solve_part1(std::istream& input)
{
    const auto square = std::stoi(read_line(input));
    if (square == 1) return "0";
    const auto ring     = find_loop(square);
    const int  side     = 2 * ring;
    const int  max_prev = (2 * ring - 1) * (2 * ring - 1);

    const int pos = square - max_prev - 1;

    const int offset = std::abs((pos % side) - (ring - 1));

    return std::to_string(ring + offset);
}

static Coord pos{0, 0};
static Coord dir{1, 0};  // right
static int   leg_len      = 1;
static int   leg_progress = 0;
static int   turns        = 0;

Coord next_spiral_coord()
{
    pos += dir;
    ++leg_progress;
    if (leg_progress == leg_len)
    {
        leg_progress = 0;
        // rotate left
        dir = {-dir.j, dir.i};
        ++turns;
        if (turns % 2 == 0)
        {
            ++leg_len;
        }
    }
    return pos;
}

void reset_context()
{
    pos          = {0, 0};
    dir          = {1, 0};  // right
    leg_len      = 1;
    leg_progress = 0;
    turns        = 0;
}

std::string solve_part2(std::istream& input)
{
    reset_context();
    std::unordered_map<Coord, int> coordinate_values = {{{0, 0}, 1}};
    int                            square            = 1;
    int                            coord_val         = 0;
    const auto                     threshold         = std::stoi(read_line(input));
    while (coord_val <= threshold)
    {
        ++square;
        Coord coord = next_spiral_coord();

        coord_val = 0;
        for (const auto& dir : DIR)
        {
            const auto it = coordinate_values.find(coord + dir);
            if (it != coordinate_values.end())
            {
                coord_val += it->second;
            }
        }
        coordinate_values.insert({coord, coord_val});
    }

    return std::to_string(coord_val);
}
