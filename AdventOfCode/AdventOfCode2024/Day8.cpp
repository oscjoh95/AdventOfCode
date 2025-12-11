#include "Day8.h"

void Day8::solve1()
{
    readMatrix(mat);

    std::set<std::pair<int, int>>                           antinodes;
    std::map<std::string, std::vector<std::pair<int, int>>> nodes;
    std::set<std::string>                                   tiles;

    for (int i = 0; i < mat.size(); i++)
    {
        for (int j = 0; j < mat.at(0).size(); j++)
        {
            std::string tile = mat.at(i).at(j);
            if (tile != ".")
            {
                nodes[tile].push_back({i, j});
                tiles.insert(tile);
            }
        }
    }

    for (auto t : tiles)
    {
        std::vector<std::pair<int, int>> v = nodes[t];

        for (int i = 0; i < v.size(); i++)
        {
            for (int j = 0; j < v.size(); j++)
            {
                if (j == i) continue;
                std::pair<int, int> antinode = {
                    v.at(i).first - (v.at(j).first - v.at(i).first),
                    v.at(i).second - (v.at(j).second - v.at(i).second)};
                if (inMatrix(antinode.first, antinode.second)) antinodes.insert(antinode);
            }
        }
    }

    mAns1 = std::to_string(antinodes.size());
}

void Day8::solve2()
{
    //readMatrix(mat);

    std::set<std::pair<int, int>>                           antinodes;
    std::map<std::string, std::vector<std::pair<int, int>>> nodes;
    std::set<std::string>                                   tiles;

    for (int i = 0; i < mat.size(); i++)
    {
        for (int j = 0; j < mat.at(0).size(); j++)
        {
            std::string tile = mat.at(i).at(j);
            if (tile != ".")
            {
                nodes[tile].push_back({i, j});
                tiles.insert(tile);
            }
        }
    }

    for (auto t : tiles)
    {
        std::vector<std::pair<int, int>> v = nodes[t];

        for (int i = 0; i < v.size(); i++)
        {
            for (int j = 0; j < v.size(); j++)
            {
                if (j == i) continue;
                std::pair<int, int> antinode = {v.at(i).first, v.at(i).second};
                std::pair<int, int> dist     = {
                    v.at(j).first - v.at(i).first, v.at(j).second - v.at(i).second};
                while (inMatrix(antinode.first, antinode.second))
                {
                    antinodes.insert(antinode);
                    antinode.first -= dist.first;
                    antinode.second -= dist.second;
                }
            }
        }
    }

    mAns2 = std::to_string(antinodes.size());
}

bool Day8::inMatrix(int i, int j)
{
    return 0 <= i && i < mat.size() && 0 <= j && j < mat.at(0).size();
}