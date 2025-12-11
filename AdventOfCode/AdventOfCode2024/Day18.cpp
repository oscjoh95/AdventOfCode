#include "Day18.h"

void Day18::solve1()
{
    int SIZE     = 71;
    int SIMBYTES = 1024;
    for (int i = 0; i < SIZE; i++)
    {
        map.push_back(std::vector<std::string>(SIZE, "."));
        best.push_back(std::vector<int>(SIZE, INT_MAX));
    }

    int fallenBytes = 0;
    while (readLine() && fallenBytes < SIMBYTES)
    {
        std::vector<int> coords;
        splitString(line, coords, ',');
        map.at(coords.at(1)).at(coords.at(0)) = "#";
        fallenBytes++;
    }

    shortestPath(0, 0, 0);

    mAns1 = std::to_string(best.at(SIZE - 1).at(SIZE - 1));

    // for (auto x : best)
    //     printVector(x);
}

void Day18::solve2()
{
    map.clear();
    best.clear();
    int SIZE     = 71;
    int SIMBYTES = 1024;
    for (int i = 0; i < SIZE; i++)
    {
        map.push_back(std::vector<std::string>(SIZE, "."));
        best.push_back(std::vector<int>(SIZE, INT_MAX));
    }

    int fallenBytes = 0;
    while (readLine())
    {
        best.clear();
        for (int i = 0; i < SIZE; i++)
        {
            best.push_back(std::vector<int>(SIZE, INT_MAX));
        }

        std::vector<int> coords;
        splitString(line, coords, ',');
        map.at(coords.at(1)).at(coords.at(0)) = "#";
        fallenBytes++;
        shortestPath(0, 0, 0);
        if (best.at(SIZE - 1).at(SIZE - 1) == INT_MAX)
        {
            mAns2 = std::to_string(coords.at(0)) + "," + std::to_string(coords.at(1));
            break;
        }
    }

    // for (auto x : best)
    //     printVector(x);
}

void Day18::shortestPath(int i, int j, int steps)
{
    if (0 > i || i >= map.size() || 0 > j || j >= map.at(0).size()) return;
    if (steps >= best.at(i).at(j) || map.at(i).at(j) == "#") return;

    best.at(i).at(j) = steps;

    if (i == map.size() - 1 && j == map.at(0).size() - 1) return;

    for (auto d : VERT_DIR)
    {
        shortestPath(i + d.first, j + d.second, steps + 1);
    }
}