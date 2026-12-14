#include "solution.hpp"

#include <cassert>
#include <optional>
#include <ranges>

#include "common/common.hpp"
char get_shape_connecting(std::vector<std::pair<int, int>>& conn_dirs)
{
    assert(conn_dirs.size() == 2);
    std::ranges::sort(conn_dirs);
    if (conn_dirs[0] == NORTH && conn_dirs[1] == WEST) return 'J';
    if (conn_dirs[0] == NORTH && conn_dirs[1] == EAST) return 'L';
    if (conn_dirs[0] == NORTH && conn_dirs[1] == SOUTH) return '|';
    if (conn_dirs[0] == WEST && conn_dirs[1] == SOUTH) return '7';
    if (conn_dirs[0] == WEST && conn_dirs[1] == EAST) return '-';
    if (conn_dirs[0] == EAST && conn_dirs[1] == SOUTH)
        return 'F';
    else
        throw std::invalid_argument("invalid solution shape");
}

char get_trace_shape(
    std::vector<std::pair<int, int>>&       known_conn,
    const std::vector<std::pair<int, int>>& known_unconn,
    const std::vector<std::pair<int, int>>& unknown)
{
    if (known_conn.size() == 2) return get_shape_connecting(known_conn);
    if (known_unconn.size() == 2)
    {
        known_conn.insert(known_conn.end(), unknown.begin(), unknown.end());
        return get_shape_connecting(known_conn);
    }
    return '.';
}

struct Connections
{
    std::vector<std::pair<int, int>> known_conn;
    std::vector<std::pair<int, int>> unknown;
    std::vector<std::pair<int, int>> known_unconn;
};
Connections get_connections(Matrix<char>& board, std::size_t i, std::size_t j)
{
    Connections conn;
    for (const auto& d : VERT_DIR)
    {
        int ii = static_cast<int>(i) + d.first;
        int jj = static_cast<int>(j) + d.second;
        if (!board.inRange(ii, jj))
        {
            conn.known_unconn.emplace_back(d);
        }
        else
        {
            const auto c = board[ii][jj];
            if (d == NORTH)
            {
                if (c == '7' || c == 'F' || c == '|')
                    conn.known_conn.emplace_back(d);
                else if (c == '.')
                    conn.unknown.emplace_back(d);
                else
                    conn.known_unconn.emplace_back(d);
            }
            if (d == EAST)
            {
                if (c == '7' || c == 'J' || c == '-')
                    conn.known_conn.emplace_back(d);
                else if (c == '.')
                    conn.unknown.emplace_back(d);
                else
                    conn.known_unconn.emplace_back(d);
            }
            if (d == SOUTH)
            {
                if (c == 'L' || c == 'J' || c == '|')
                    conn.known_conn.emplace_back(d);
                else if (c == '.')
                    conn.unknown.emplace_back(d);
                else
                    conn.known_unconn.emplace_back(d);
            }
            if (d == WEST)
            {
                if (c == 'L' || c == 'F' || c == '-')
                    conn.known_conn.emplace_back(d);
                else if (c == '.')
                    conn.unknown.emplace_back(d);
                else
                    conn.known_unconn.emplace_back(d);
            }
        }
    }
    return conn;
}

bool fill_cell(Matrix<char>& board, std::size_t i, std::size_t j)
{
    auto conn = get_connections(board, i, j);

    board[i][j] = get_trace_shape(conn.known_conn, conn.known_unconn, conn.unknown);
    return board[i][j] != '.';
}

std::size_t get_cost(char shape, std::size_t i, std::size_t j)
{
    std::size_t cost = 0;
    switch (shape)
    {
        case '|':
            cost = 2;
            break;
        case '-':
            cost = 3;
            break;
        case 'F':
            cost = 5;
            break;
        case '7':
            cost = 7;
            break;
        case 'L':
            cost = 11;
            break;
        case 'J':
            cost = 13;
            break;
        default:
            return 0;
    }
    return cost * (1 + i + 1000 * j);
}

void fill_board(Matrix<char>& board)
{
    std::deque<Coord> q;
    for (std::size_t i = 0; i < board.size(); ++i)
    {
        for (std::size_t j = 0; j < board[i].size(); ++j)
        {
            q.emplace_back(i, j);
        }
    }

    while (!q.empty())
    {
        auto curr = q.front();
        q.pop_front();
        if (!board.inRange(curr.i, curr.j) || board[curr.i][curr.j] != '.') continue;

        if (fill_cell(board, curr.i, curr.j))
        {
            for (const auto& d : VERT_DIR)
            {
                q.emplace_back(curr.i + d.first, curr.j + d.second);
            }
        }
    }
}

std::string solve_part1(std::istream& input)
{
    auto board = readMatrix<char>(input);

    fill_board(board);

    std::size_t cost = 0;
    for (std::size_t i = 0; i < board.size(); ++i)
    {
        for (std::size_t j = 0; j < board[i].size(); ++j)
        {
            cost += get_cost(board[i][j], i, j);
        }
    }

    return std::to_string(cost);
}
//-------------------------------------
enum class EdgeState
{
    Unknown,
    Selected,
    Rejected
};

struct Edge
{
    int                 a;
    int                 b;
    std::pair<int, int> dir_from_a;
    EdgeState           state = EdgeState::Unknown;
};

struct Graph
{
    Matrix<int>                   vertex_ids;  // Board position -> vertex ID (-1 = no vertex)
    std::vector<Coord>            positions;
    std::vector<Edge>             edges;
    std::vector<std::vector<int>> incident_edges;
};

Graph build_graph(const Matrix<char>& board)
{
    Graph graph;

    graph.vertex_ids = Matrix<int>(board.size(), board[0].size(), -1);

    for (int i = 0; i < static_cast<int>(board.size()); ++i)
    {
        for (int j = 0; j < static_cast<int>(board[i].size()); ++j)
        {
            if (board[i][j] == '#') continue;

            int id = static_cast<int>(graph.positions.size());

            graph.vertex_ids[i][j] = id;
            graph.positions.emplace_back(i, j);
            graph.incident_edges.emplace_back();
        }
    }

    auto add_edge = [&](int a, int b, std::pair<int, int> dir) {
        int edge_id = static_cast<int>(graph.edges.size());

        graph.edges.push_back({a, b, dir});

        graph.incident_edges[a].push_back(edge_id);
        graph.incident_edges[b].push_back(edge_id);
    };

    for (int i = 0; i < static_cast<int>(board.size()); ++i)
    {
        for (int j = 0; j < static_cast<int>(board[i].size()); ++j)
        {
            int a = graph.vertex_ids[i][j];

            if (a == -1) continue;

            // Right
            if (j + 1 < static_cast<int>(board[i].size()))
            {
                int b = graph.vertex_ids[i][j + 1];

                if (b != -1) add_edge(a, b, EAST);
            }

            // Down
            if (i + 1 < static_cast<int>(board.size()))
            {
                int b = graph.vertex_ids[i + 1][j];

                if (b != -1) add_edge(a, b, SOUTH);
            }
        }
    }

    return graph;
}

enum class EdgePermission
{
    Required,
    Allowed,
    Forbidden
};
EdgePermission get_edge_permission(const std::pair<int, int>& entry_direction, const char shape)
{
    switch (shape)
    {
        case '.':
            return EdgePermission::Allowed;
        case '-':
            if (entry_direction == SOUTH || entry_direction == NORTH)
                return EdgePermission::Forbidden;
            if (entry_direction == WEST || entry_direction == EAST) return EdgePermission::Required;
            break;
        case '|':
            if (entry_direction == WEST || entry_direction == EAST)
                return EdgePermission::Forbidden;
            if (entry_direction == SOUTH || entry_direction == NORTH)
                return EdgePermission::Required;
            break;
        case '7':
            if (entry_direction == NORTH || entry_direction == EAST)
                return EdgePermission::Forbidden;
            if (entry_direction == WEST || entry_direction == SOUTH)
                return EdgePermission::Required;
            break;
        case 'F':
            if (entry_direction == NORTH || entry_direction == WEST)
                return EdgePermission::Forbidden;
            if (entry_direction == EAST || entry_direction == SOUTH)
                return EdgePermission::Required;
            break;
        case 'J':
            if (entry_direction == SOUTH || entry_direction == EAST)
                return EdgePermission::Forbidden;
            if (entry_direction == WEST || entry_direction == NORTH)
                return EdgePermission::Required;
            break;
        case 'L':
            if (entry_direction == SOUTH || entry_direction == WEST)
                return EdgePermission::Forbidden;
            if (entry_direction == EAST || entry_direction == NORTH)
                return EdgePermission::Required;
            break;
        default:
            break;
    }
    throw std::invalid_argument("Invalid shape or direction");
}

bool initialize_edge_states(const Matrix<char>& board, Graph& graph)
{
    for (auto& edge : graph.edges)
    {
        const auto& a_coord     = graph.positions[edge.a];
        const auto& b_coord     = graph.positions[edge.b];
        const auto  a_shape     = board[a_coord.i][a_coord.j];
        const auto  b_shape     = board[b_coord.i][b_coord.j];
        const auto  perm_a_to_b = get_edge_permission(edge.dir_from_a, a_shape);
        const auto  perm_b_to_a =
            get_edge_permission({-edge.dir_from_a.first, -edge.dir_from_a.second}, b_shape);

        const bool required =
            perm_a_to_b == EdgePermission::Required || perm_b_to_a == EdgePermission::Required;

        const bool forbidden =
            perm_a_to_b == EdgePermission::Forbidden || perm_b_to_a == EdgePermission::Forbidden;

        if (required && forbidden) return false;

        if (required)
            edge.state = EdgeState::Selected;
        else if (forbidden)
            edge.state = EdgeState::Rejected;
        else
            edge.state = EdgeState::Unknown;
    }
    return true;
}

bool update_edge(Graph& graph, int edge_id, EdgeState new_state)
{
    auto& state = graph.edges[edge_id].state;

    if (state == new_state) return true;

    if (state != EdgeState::Unknown) return false;

    state = new_state;
    return true;
}

bool propagate(Graph& graph)
{
    bool changed;

    do
    {
        changed = false;

        for (std::size_t vertex = 0; vertex < graph.incident_edges.size(); ++vertex)
        {
            int selected = 0;
            int unknown  = 0;

            for (int edge_id : graph.incident_edges[vertex])
            {
                switch (graph.edges[edge_id].state)
                {
                    case EdgeState::Selected:
                        ++selected;
                        break;
                    case EdgeState::Unknown:
                        ++unknown;
                        break;
                    case EdgeState::Rejected:
                        break;
                }
            }

            // Too many selected edges.
            if (selected > 2) return false;

            // Not enough available edges.
            if (selected + unknown < 2) return false;

            // Already have two selected edges.
            if (selected == 2)
            {
                for (int edge_id : graph.incident_edges[vertex])
                {
                    if (graph.edges[edge_id].state == EdgeState::Unknown)
                    {
                        if (!update_edge(graph, edge_id, EdgeState::Rejected)) return false;

                        changed = true;
                    }
                }
            }
            // Every remaining available edge is required.
            else if (selected + unknown == 2)
            {
                for (int edge_id : graph.incident_edges[vertex])
                {
                    if (graph.edges[edge_id].state == EdgeState::Unknown)
                    {
                        if (!update_edge(graph, edge_id, EdgeState::Selected)) return false;

                        changed = true;
                    }
                }
            }
        }

    } while (changed);

    return true;
}

bool is_complete(const Graph& graph)
{
    return std::ranges::count_if(graph.edges, [](const auto& edge) {
               return edge.state != EdgeState::Unknown;
           }) == graph.edges.size();
}

bool is_single_cycle(const Graph& graph)
{
    std::size_t count = 0;
    auto        curr  = 0;
    auto        last  = -1;
    do
    {
        ++count;
        Edge next;
        for (const auto edge_id : graph.incident_edges[curr])
        {
            if (edge_id == last) continue;
            if (graph.edges[edge_id].state == EdgeState::Selected)
            {
                last = edge_id;
                next = graph.edges[edge_id];
                break;
            }
        }
        curr = next.a == curr ? next.b : next.a;
    } while (curr != 0);

    return count == graph.positions.size();
}

bool has_premature_cycle(const Graph& graph)
{
    const std::size_t n = graph.positions.size();
    std::vector<bool> visited(n, false);

    for (std::size_t start = 0; start < n; ++start)
    {
        if (visited[start]) continue;

        std::vector<int> stack{static_cast<int>(start)};
        std::vector<int> component;
        bool             closed = true;

        while (!stack.empty())
        {
            const int vertex = stack.back();
            stack.pop_back();

            if (visited[vertex]) continue;

            visited[vertex] = true;
            component.push_back(vertex);

            int selected = 0;

            for (int edge_id : graph.incident_edges[vertex])
            {
                const auto& edge = graph.edges[edge_id];

                if (edge.state != EdgeState::Selected) continue;

                ++selected;

                const int neighbour = edge.a == vertex ? edge.b : edge.a;

                if (!visited[neighbour]) stack.push_back(neighbour);
            }

            if (selected != 2) closed = false;
        }

        if (closed && component.size() < n) return true;
    }

    return false;
}

bool solve(Graph& graph)
{
    if (!propagate(graph)) return false;
    if (has_premature_cycle(graph)) return false;

    if (is_complete(graph) && is_single_cycle(graph)) return true;

    for (std::size_t edge_id = 0; edge_id < graph.edges.size(); ++edge_id)
    {
        if (graph.edges[edge_id].state == EdgeState::Unknown)
        {
            Graph branch                = graph;
            branch.edges[edge_id].state = EdgeState::Selected;
            if (solve(branch))
            {
                graph = std::move(branch);
                return true;
            }
            branch                      = graph;
            branch.edges[edge_id].state = EdgeState::Rejected;
            if (solve(branch))
            {
                graph = std::move(branch);
                return true;
            }
            return false;
        }
    }
    return false;
}

std::size_t calculate_cost(const Matrix<char>& board, const Graph& graph)
{
    std::size_t total = 0;

    for (std::size_t id = 0; id < graph.positions.size(); ++id)
    {
        const auto&                      pos   = graph.positions[id];
        const auto&                      edges = graph.incident_edges[id];
        std::vector<std::pair<int, int>> dirs;
        for (const auto& edge_id : edges)
        {
            const auto& edge = graph.edges[edge_id];
            if (edge.state == EdgeState::Selected)
            {
                if (edge.a == id)
                {
                    dirs.emplace_back(edge.dir_from_a);
                }
                else
                {
                    dirs.emplace_back(-edge.dir_from_a.first, -edge.dir_from_a.second);
                }
            }
        }
        const char shape = get_shape_connecting(dirs);

        total += get_cost(shape, pos.i, pos.j);
    }

    return total;
}

std::string solve_part2(std::istream& input)
{
    auto board = readMatrix<char>(input);

    // Build the graph
    auto graph = build_graph(board);

    // Initialize edges
    initialize_edge_states(board, graph);

    // Solve
    bool x = solve(graph);

    return std::to_string(calculate_cost(board, graph));
}
