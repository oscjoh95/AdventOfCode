#include "solution.hpp"

#include <optional>
#include <ranges>

#include "common/common.hpp"

std::unordered_map<int, std::vector<int>> parse_input(std::istream& input)
{
    std::unordered_map<int, std::vector<int>> nodes;
    for (const auto& line : read_vertical_vector<std::string>(input))
    {
        std::vector<int>         connections;
        std::vector<std::string> inp     = splitString<std::string>(line, '-');
        const auto               node_id = std::stoi(inp[0]);
        for (const auto& child : splitString<std::string>(inp[1], ','))
        {
            const auto child_id = std::stoi(child);
            connections.push_back(child_id);
            nodes[child_id].push_back(node_id);
        }
        auto& vec = nodes[node_id];
        vec.insert(vec.end(), connections.begin(), connections.end());
    }
    return nodes;
}

int get_center(const std::unordered_map<int, std::vector<int>>& nodes)
{
    // BFS from corners, last element will be center one
    std::deque<int> q;
    std::set<int>   visited;
    for (const auto& [id, connections] : nodes)
    {
        if (connections.size() == 2)
        {
            q.push_back(id);
            visited.insert(id);
        }
    }

    int last = 0;
    while (!q.empty())
    {
        auto curr = q.front();
        q.pop_front();
        for (const auto& conn : nodes.at(curr))
        {
            if (visited.emplace(conn).second)
            {
                q.emplace_back(conn);
            }
        }
        last = curr;
    }
    return last;
}

std::string solve_part1(std::istream& input)
{
    const auto nodes = parse_input(input);

    return std::to_string(get_center(nodes));
}
//-----------------------------------------

bool share_2_neighbor(const std::unordered_map<int, std::vector<int>>& nodes, int n1, int n2)
{
    int count = 0;
    for (const auto& a : nodes.at(n1))
    {
        for (const auto& b : nodes.at(n2))
        {
            if (a == b)
            {
                ++count;
            }
        }
    }
    return count == 2;
}

std::optional<int>
find_opposite_neighbor(const std::unordered_map<int, std::vector<int>>& nodes, int center, int node)
{
    for (const auto& n : nodes.at(center))
    {
        if (n == node) continue;
        // Does not share neighbor with node so must be opposite
        if (!share_2_neighbor(nodes, n, node)) return n;
    }
    return std::nullopt;
}

std::unordered_map<int, Coord> get_geometry(const std::unordered_map<int, std::vector<int>>& nodes)
{
    std::unordered_map<int, Coord> result;

    const auto center = get_center(nodes);

    std::deque<int> q;

    // Insert center and its children to fix the orientation of the grid
    const auto east = nodes.at(center)[0];
    result[center]  = {0, 0};  // Set center as (0,0)
    result[east]    = {1, 0};  // Set its first child as (1,0)

    const auto opp = find_opposite_neighbor(nodes, center, east);
    result[*opp]   = {-1, 0};
    std::vector<int> tmp;
    for (const auto& node : nodes.at(center))
    {
        if (node == east || node == *opp) continue;
        tmp.push_back(node);
    }
    // The last two childrens' location doesn't matter since both options are valid
    result[tmp[0]] = {0, 1};
    result[tmp[1]] = {0, -1};

    q.emplace_back(east);
    q.emplace_back(*opp);
    q.emplace_back(tmp[0]);
    q.emplace_back(tmp[1]);

    while (!q.empty())
    {
        const auto curr = q.front();
        q.pop_front();

        const auto& neighbors = nodes.at(curr);

        for (const auto& n : neighbors)
        {
            if (result.contains(n)) continue;
            if (auto opposite = find_opposite_neighbor(nodes, curr, n);
                opposite && result.contains(*opposite))
            {
                const auto dir = result.at(curr) - result.at(*opposite);
                result[n]      = result.at(curr) + dir;
            }
            else  // Must have two neighbors with known coordinates
            {
                std::vector<Coord> known_neighbor_coords;
                for (const auto& neigh : nodes.at(n))
                {
                    if (result.contains(neigh))
                    {
                        known_neighbor_coords.push_back(result.at(neigh));
                    }
                }
                // Construct candidate coords
                Coord cand1 = {known_neighbor_coords.at(0).i, known_neighbor_coords.at(1).j};
                Coord cand2 = {known_neighbor_coords.at(1).i, known_neighbor_coords.at(0).j};

                for (const auto& neigh : nodes.at(curr))
                {
                    auto it = result.find(neigh);
                    if (it != result.end() && it->second == cand1)
                    {
                        result[n] = cand2;
                        break;
                    }
                    else if (it != result.end() && it->second == cand2)
                    {
                        result[n] = cand1;
                        break;
                    }
                }
            }

            q.push_back(n);
        }
    }

    return result;
}

void rotate_90(Coord& point, const Coord& pivot)
{
    const auto x = point.i - pivot.i;
    const auto y = point.j - pivot.j;

    point.i = pivot.i - y;
    point.j = pivot.j + x;
}

void flip_horizontal(Coord& point, const Coord& pivot)
{
    point.i = 2 * pivot.i - point.i;
}

void flip_vertical(Coord& point, const Coord& pivot)
{
    point.j = 2 * pivot.j - point.j;
}

constexpr Coord id1_coord = {47, 30};
constexpr Coord id2_coord = {29, 59};
constexpr Coord id3_coord = {56, 35};
constexpr int wanted_id = 2026;

bool test_rotations(std::unordered_map<int, Coord>& geometry)
{
    for (int i = 0; i < 4; ++i)
    {
        for (auto& coord : std::ranges::views::values(geometry))
            rotate_90(coord, geometry[1]);

        if (geometry[1] == id1_coord && geometry[2] == id2_coord && geometry[3] == id3_coord)
            return true;
    }
    return false;
}


std::string solve_part2(std::istream& input)
{
    const auto graph_structure = parse_input(input);
    auto       geometry        = get_geometry(graph_structure);

    // First translate the coordinate system to align with id1
    Coord translation = id1_coord - geometry[1];
    for (auto& coord : std::ranges::views::values(geometry))
        coord += translation;

    if (test_rotations(geometry))
        return std::to_string(geometry[wanted_id].i) + "," + std::to_string(geometry[wanted_id].j);

    for (auto& coord : std::ranges::views::values(geometry))
        flip_horizontal(coord, geometry[1]);

    if (test_rotations(geometry))
        return std::to_string(geometry[wanted_id].i) + "," + std::to_string(geometry[wanted_id].j);

    for (auto& coord : std::ranges::views::values(geometry))
        flip_vertical(coord, geometry[1]);

    if (test_rotations(geometry))
        return std::to_string(geometry[wanted_id].i) + "," + std::to_string(geometry[wanted_id].j);

    for (auto& coord : std::ranges::views::values(geometry))
        flip_horizontal(coord, geometry[1]);

    if (test_rotations(geometry))
        return std::to_string(geometry[wanted_id].i) + "," + std::to_string(geometry[wanted_id].j);

    return "0";
}
