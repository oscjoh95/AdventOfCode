#include "solution.hpp"

#include <cassert>
#include <optional>
#include <queue>
#include <unordered_set>

#include "common/common.hpp"
std::optional<std::size_t>
get_shortest_path(const Matrix<char>& grid, const Coord from, const Coord to)
{
    std::deque<std::pair<Coord, std::size_t>> q;
    q.emplace_back(from, 0);
    std::set<Coord> visited;

    while (!q.empty())
    {
        auto [curr, steps] = q.front();
        q.pop_front();
        visited.insert(curr);

        if (curr == to) return steps;

        for (const auto& d : VERT_DIR)
        {
            auto new_coord = curr + d;
            if (!grid.inRange(new_coord.i, new_coord.j) || grid[new_coord.i][new_coord.j] == '#')
                continue;
            if (visited.contains(new_coord)) continue;

            q.emplace_back(new_coord, steps + 1);
        }
    }

    // No path
    return std::nullopt;
}

std::size_t solve(const Matrix<char>& grid)
{
    // Find start and end positions
    std::vector<Coord> start_positions;
    std::vector<Coord> end_positions;
    for (std::size_t i = 0; i < grid.size(); ++i)
    {
        for (std::size_t j = 0; j < grid[0].size(); ++j)
        {
            if (grid[i][j] == '@') start_positions.emplace_back(i, j);
            if (grid[i][j] == 'S') end_positions.emplace_back(i, j);
        }
    }

    // Get shortest path from start to end position for each robot
    std::size_t res = 0;
    for (std::size_t i = 0; i < start_positions.size(); ++i)
        res += *get_shortest_path(grid, start_positions[i], end_positions[i]);

    return res;
}

std::string solve_part1(std::istream& input)
{
    std::size_t res = 1;
    for (auto grid = readMatrix<char>(input); !grid.empty(); grid = readMatrix<char>(input))
    {
        res *= solve(grid);
    }
    return std::to_string(res);
}

//---------------------------------------------
struct RobotGraph
{
    struct State
    {
        std::array<int, 4> transitions{};
        bool               is_shelter = false;
    };

    std::vector<State> states;
    std::vector<int>   initial_positions;
    std::vector<int>   shelter_positions;
    std::vector<int>   distances;
};

RobotGraph build_graph(const Matrix<char>& grid)
{
    RobotGraph                     graph;
    std::unordered_map<Coord, int> state_map;

    // Assign state ids to all valid tiles.
    for (int i = 0; i < grid.size(); ++i)
    {
        for (int j = 0; j < grid[i].size(); ++j)
        {
            if (grid[i][j] == '#') continue;

            Coord pos{i, j};
            int   id = static_cast<int>(graph.states.size());

            state_map.emplace(pos, id);

            RobotGraph::State state{};
            if (grid[i][j] == 'S')
            {
                state.is_shelter = true;
                graph.shelter_positions.emplace_back(id);
            }

            graph.states.emplace_back(state);

            if (grid[i][j] == '@') graph.initial_positions.emplace_back(id);
        }
    }

    // Populate transitions.
    for (const auto& [pos, id] : state_map)
    {
        for (std::size_t d = 0; d < VERT_DIR.size(); ++d)
        {
            auto next = pos + VERT_DIR[d];

            auto it = state_map.find(next);

            graph.states[id].transitions[d] = it != state_map.end() ? it->second : id;
        }
    }

    // Precompute distances for search
    graph.distances = std::vector<int>(graph.states.size(), -1);
    for (const auto& end_id : graph.shelter_positions)
    {
        std::deque<std::pair<std::size_t, std::size_t>> q;
        q.emplace_back(end_id, 0);
        std::unordered_set<std::size_t> visited;
        visited.emplace(end_id);

        while (!q.empty())
        {
            auto [curr, steps] = q.front();
            q.pop_front();
            graph.distances[curr] = steps;

            for (std::size_t i = 0; i < 4; ++i)
            {
                const auto next = graph.states[curr].transitions[i];
                if (visited.insert(next).second)
                {
                    q.emplace_back(next, steps + 1);
                }
            }
        }
    }

    return graph;
}

struct CombinedState
{
    std::vector<int> positions;

    bool operator==(const CombinedState&) const = default;
};
struct CombinedStateHash
{
    std::size_t operator()(const CombinedState& state) const noexcept
    {
        std::size_t seed = 0;
        for (int pos : state.positions)
        {
            seed ^= std::hash<int>{}(pos) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
};

int heuristic(const RobotGraph& graph, const CombinedState& state)
{
    int result = 0;

    for (std::size_t i = 0; i < state.positions.size(); ++i)
    {
        int distance = graph.distances[state.positions[i]];
        assert(distance != -1);

        result = std::max(result, distance);
    }

    return result;
}

CombinedState transition(const RobotGraph& graph, const CombinedState& state, int direction)
{
    CombinedState next = state;

    for (std::size_t i = 0; i < state.positions.size(); ++i)
    {
        next.positions[i] = graph.states[state.positions[i]].transitions[direction];
    }

    return next;
}

struct SearchNode
{
    CombinedState state;
    int           g;
    int           f;
};

struct CompareNodes
{
    bool operator()(const SearchNode& a, const SearchNode& b) const { return a.f > b.f; }
};

bool is_goal(const RobotGraph& graph, const CombinedState& state)
{
    return std::ranges::all_of(state.positions, [&](int pos) {
        return graph.states[pos].is_shelter;
    });
}

std::size_t solve_a_star_ish(const RobotGraph& graph, const CombinedState& state)
{
    std::unordered_map<CombinedState, int, CombinedStateHash> best_cost;
    best_cost[state] = 0;
    std::priority_queue<SearchNode, std::vector<SearchNode>, CompareNodes> queue;
    queue.push({state, 0, heuristic(graph, state)});

    while (!queue.empty())
    {
        auto current = queue.top();
        queue.pop();

        if (current.g != best_cost[current.state]) continue;

        if (is_goal(graph, current.state)) return current.g;

        for (std::size_t i = 0; i < 4; ++i)
        {
            auto next = transition(graph, current.state, i);
            auto new_g = current.g + 1;

            if (!best_cost.contains(next) || new_g < best_cost[next])
            {
                best_cost[next] = new_g;

                auto new_f = new_g + heuristic(graph, next);

                queue.push({next, new_g, new_f});
            }
        }
    }
    throw std::runtime_error("No solution found for graph");
    return 0; // Unreachable
}

std::string solve_part2(std::istream& input)
{
    std::size_t res = 1;
    for (auto grid = readMatrix<char>(input); !grid.empty(); grid = readMatrix<char>(input))
    {
        auto          graph = build_graph(grid);
        CombinedState state{graph.initial_positions};
        res *= solve_a_star_ish(graph, state);
    }
    return std::to_string(res);
}
