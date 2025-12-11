#include "Day20.h"

void Day20::solve1()
{
    readMatrix(map);

    start = findMatrix(map, "S");
    end   = findMatrix(map, "E");

    map.at(start.first).at(start.second) = ".";
    map.at(end.first).at(end.second)     = ".";

    for (int x = 0; x < map.size(); x++)
    {
        best.push_back(std::vector<int>(map.at(0).size(), INT_MAX));
    }
    fillBest();

    int ans = 0;
    for (auto sc : shortcuts)
    {
        int saved = std::abs(
                        best.at(sc.first.first).at(sc.first.second) -
                        best.at(sc.second.first).at(sc.second.second)) -
                    2;
        if (saved >= 100) ans++;
    }
    mAns1 = std::to_string(ans / 2);
}

void Day20::solve2()
{
    shortcuts.clear();
    int MIN_TIMESAVE = 100;
    for (int i = 0; i < map.size(); i++)
    {
        for (int j = 0; j < map.at(0).size(); j++)
        {
            if (map.at(i).at(j) != "#")
                findShortcuts({i, j}, MIN_TIMESAVE);
        }
    }

    mAns2 = std::to_string(shortcuts.size());
}

void Day20::findShortcuts(std::pair<int, int> start, int minTimeSave)
{
    Matrix<bool> visited;
    for (int x = 0; x < map.size(); x++)
        visited.push_back(std::vector<bool>(map.at(0).size(), false));
    std::queue<std::pair<std::pair<int, int>, int>> q;
    q.push({{start.first, start.second}, 0});
    std::map<std::pair<int, int>, int> _shortcuts;

    while (!q.empty())
    {
        auto n     = q.front();
        int  i     = n.first.first;
        int  j     = n.first.second;
        int  steps = n.second;
        q.pop();
        if (0 > i || i >= map.size() || 0 > j || j >= map.at(0).size()) continue;
        if (map.at(i).at(j) != "#")
        {
            if (_shortcuts.find({i, j}) == _shortcuts.end() || _shortcuts[{i, j}] > steps)
            {
                _shortcuts[{i, j}] = steps;
            }
        }
        if (visited.at(i).at(j)) continue;
        visited.at(i).at(j) = true;
        if (steps < 20)
        {
            for (auto d : VERT_DIR)
            {
                q.push({{i + d.first, j + d.second}, steps + 1});
            }
        }
    }

    for (auto sc : _shortcuts)
    {
        if (best.at(sc.first.first).at(sc.first.second) - best.at(start.first).at(start.second) -
                sc.second >=
            minTimeSave)
        {
            shortcuts.push_back({{start.first, start.second}, {sc.first.first, sc.first.second}});
        }
    }
}

void Day20::fillBest()
{
    std::queue<std::pair<std::pair<int, int>, int>> q;

    q.push({{start.first, start.second}, 0});

    while (!q.empty())
    {
        auto n     = q.front();
        int  i     = n.first.first;
        int  j     = n.first.second;
        int  steps = n.second;
        q.pop();
        if (0 > i || i >= map.size() || 0 > j || j >= map.at(0).size()) continue;
        if (map.at(i).at(j) == "#")
        {
            if (i < map.at(0).size() - 1 && i > 0 && map.at(i + 1).at(j) == "." &&
                map.at(i - 1).at(j) == ".")
            {
                shortcuts.push_back({{i + 1, j}, {i - 1, j}});
            }
            if (j < map.at(0).size() - 1 && j > 0 && map.at(i).at(j + 1) == "." &&
                map.at(i).at(j - 1) == ".")
            {
                shortcuts.push_back({{i, j + 1}, {i, j - 1}});
            }
            continue;
        }
        if (best.at(i).at(j) <= steps) continue;
        best.at(i).at(j) = steps;

        for (auto d : VERT_DIR)
        {
            q.push({{i + d.first, j + d.second}, steps + 1});
        }
    }
}