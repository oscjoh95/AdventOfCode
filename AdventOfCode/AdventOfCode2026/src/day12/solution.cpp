#include "solution.hpp"

#include <array>
#include <cmath>
#include <queue>
#include <ranges>
#include <unordered_set>

#include "common/common.hpp"

struct Edge
{
    std::size_t to;
    std::size_t cost;
};

struct Node
{
    std::vector<Edge> edges;
};

enum Entrance : std::size_t
{
    North = 0,
    West  = 1,
    South = 2,
    East  = 3
};
constexpr std::array entrances{Entrance::North, Entrance::West, Entrance::South, Entrance::East};

std::size_t node_index(std::size_t row, std::size_t col, Entrance side, std::size_t width)
{
    return (row * width + col) * 4 + static_cast<std::size_t>(side);
}

struct Graph
{
    std::vector<Node> nodes;
};

struct Room
{
    char         id;
    Matrix<char> recursive_representation;
    Graph        graph;
};

void add_edge(Graph& graph, std::size_t from, std::size_t to, std::size_t cost)
{
    graph.nodes[from].edges.emplace_back(to, cost);
    graph.nodes[to].edges.emplace_back(from, cost);
}

void add_nodes(Graph& graph, const std::size_t rows, const std::size_t cols)
{
    for (std::size_t row = 0; row < rows; ++row)
    {
        for (std::size_t col = 0; col < cols; ++col)
        {
            for (std::size_t side = 0; side < 4; ++side)
            {
                graph.nodes.emplace_back();
            }
        }
    }
}

Graph get_room_graph(const Matrix<char>& grid)
{
    Graph graph;
    add_nodes(graph, 1, 1);

    const int                  grid_size       = grid.size();
    const std::array<Coord, 4> entrance_coords = {
        {{0, grid_size / 2},
         {grid_size / 2, 0},
         {grid_size - 1, grid_size / 2},
         {grid_size / 2, grid_size - 1}}};

    for (const auto& from : entrances)
    {
        const auto                                entrance = entrance_coords[from];
        std::deque<std::pair<Coord, std::size_t>> q;
        std::unordered_set<Coord>                 visited;

        // Initialize
        q.emplace_back(entrance, 0);
        visited.insert(entrance);

        while (!q.empty())
        {
            const auto [curr, steps] = q.front();
            q.pop_front();

            for (const auto& to : entrances)
            {
                if (from == to) continue;
                if (curr == entrance_coords[to])
                {
                    graph.nodes[from].edges.emplace_back(to, steps);
                }
            }

            for (const auto d : VERT_DIR)
            {
                auto new_coord = curr + d;
                if (!grid.inRange(new_coord.i, new_coord.j) ||
                    grid[new_coord.i][new_coord.j] == '#')
                    continue;
                if (visited.insert(new_coord).second)
                {
                    q.emplace_back(new_coord, steps + 1);
                }
            }
        }
    }

    return graph;
}

Room parse_room(std::istream& input)
{
    Room room;
    room.id = splitString<std::string>(read_line(input), '"')[1][0];
    read_line(input);  // Empty line

    room.recursive_representation = readMatrix<char>(input);
    room.graph                    = get_room_graph(readMatrix<char>(input));

    read_line(input);  // Empty line
    return room;
}

std::unordered_map<char, Room> parse_rooms(std::istream& input)
{
    std::unordered_map<char, Room> rooms;
    while (!input.eof())
    {
        const auto room = parse_room(input);
        rooms.emplace(room.id, std::move(room));
    }
    return rooms;
}

Graph compose_room(const Matrix<char>& representation, const std::unordered_map<char, Room>& rooms)
{
    const auto grid_size = representation.size();
    Graph      graph;
    // Add nodes to graph
    add_nodes(graph, grid_size, grid_size);

    // Internal room connections
    for (std::size_t row = 0; row < grid_size; ++row)
    {
        for (std::size_t col = 0; col < grid_size; ++col)
        {
            const auto& room = rooms.at(representation[row][col]);
            for (const auto& side : entrances)
            {
                const auto from = node_index(row, col, side, grid_size);
                for (const auto& edge : room.graph.nodes[node_index(0, 0, side, 1)].edges)
                {
                    const auto to = node_index(row, col, static_cast<Entrance>(edge.to), grid_size);
                    graph.nodes[from].edges.emplace_back(to, edge.cost);
                }
            }
        }
    }

    // Connections between internal rooms
    for (std::size_t row = 0; row < grid_size; ++row)
    {
        for (std::size_t col = 0; col < grid_size; ++col)
        {
            for (const auto& side : entrances)
            {
                const auto node_id = node_index(row, col, side, grid_size);
                switch (side)
                {
                    case Entrance::North:
                        if (row > 0)
                        {
                            graph.nodes[node_id].edges.emplace_back(
                                node_index(row - 1, col, Entrance::South, grid_size), 1);
                        }
                        break;
                    case Entrance::West:
                        if (col > 0)
                        {
                            graph.nodes[node_id].edges.emplace_back(
                                node_index(row, col - 1, Entrance::East, grid_size), 1);
                        }
                        break;
                    case Entrance::South:
                        if (row + 1 < grid_size)
                        {
                            graph.nodes[node_id].edges.emplace_back(
                                node_index(row + 1, col, Entrance::North, grid_size), 1);
                        }
                        break;
                    case Entrance::East:
                        if (col + 1 < grid_size)
                        {
                            graph.nodes[node_id].edges.emplace_back(
                                node_index(row, col + 1, Entrance::West, grid_size), 1);
                        }
                        break;
                }
            }
        }
    }

    return graph;
}

constexpr std::size_t INF = std::numeric_limits<std::size_t>::max();
using QueueNode           = std::pair<std::size_t, std::size_t>;
std::vector<std::size_t> dijkstra(const Graph& graph, std::size_t start)
{
    std::priority_queue<QueueNode, std::vector<QueueNode>, std::greater<>> q;
    std::vector<std::size_t> res(graph.nodes.size(), INF);
    res[start] = 0;
    q.emplace(0, start);

    while (!q.empty())
    {
        const auto [distance, node] = q.top();
        q.pop();

        if (distance != res[node]) continue;

        for (const auto edge : graph.nodes[node].edges)
        {
            const auto new_distance = distance + edge.cost;

            if (new_distance < res[edge.to])
            {
                res[edge.to] = new_distance;
                q.emplace(new_distance, edge.to);
            }
        }
    }
    return res;
}

Graph compress_room(const Room& room)
{
    const auto grid_size = room.recursive_representation.size();

    Graph graph;
    add_nodes(graph, 1, 1);
    const std::array<std::size_t, 4> entrance_node_ids = {
        node_index(0, grid_size / 2, Entrance::North, grid_size),
        node_index(grid_size / 2, 0, Entrance::West, grid_size),
        node_index(grid_size - 1, grid_size / 2, Entrance::South, grid_size),
        node_index(grid_size / 2, grid_size - 1, Entrance::East, grid_size)};

    for (const auto& from : entrances)
    {
        const auto distances = dijkstra(room.graph, entrance_node_ids[from]);
        for (const auto& to : entrances)
        {
            if (to == from) continue;
            if (distances[entrance_node_ids[to]] == INF) continue;
            graph.nodes[from].edges.emplace_back(to, distances[entrance_node_ids[to]]);
        }
    }

    return graph;
}

Room expand_room(const Room& room, const std::unordered_map<char, Room>& rooms)
{
    auto expanded = compose_room(room.recursive_representation, rooms);

    Room res  = room;
    res.graph = std::move(expanded);
    res.graph = compress_room(res);
    return res;
}

//---------------------

std::string solve_part1(std::istream& input)
{
    auto rooms = parse_rooms(input);

    std::unordered_map<char, Room> result;

    for (std::size_t i = 0; i < 9; ++i)
    {
        result.clear();
        for (const auto& id : std::ranges::views::keys(rooms))
        {
            result[id] = expand_room(rooms.at(id), rooms);
        }
        std::swap(result, rooms);
    }

    const auto distances = dijkstra(rooms['T'].graph, Entrance::West);
    return std::to_string(distances[Entrance::East]);
}

std::string solve_part2(std::istream& input)
{
    return "0";
}
