#include "Day10.h"

void Day10::solve1()
{
    readMatrix(map);

    int ans = 0;
    for (int i = 0; i < map.size(); i++)
    {
        for (int j = 0; j < map.at(0).size(); j++)
        {
            if (map.at(i).at(j) == 0)
            {
                ans += search(i, j, true);
                searched.clear();
            }
        }
    }
    mAns1 = std::to_string(ans);
}

void Day10::solve2()
{
    map.clear();
    readMatrix(map);

    int ans = 0;
    for (int i = 0; i < map.size(); i++)
    {
        for (int j = 0; j < map.at(0).size(); j++)
        {
            if (map.at(i).at(j) == 0)
            {
                ans += search(i, j, false);
                searched.clear();
            }
        }
    }
    mAns2 = std::to_string(ans);
}

int Day10::search(int i, int j, bool useMem)
{
    if (useMem && searched.count({i, j}) > 0) return 0;
    searched.insert({i, j});
    if (map.at(i).at(j) == 9) return 1;
    int res = 0;
    for (auto d : VERT_DIR)
    {
        if (onMap(i + d.first, j + d.second) &&
            map.at(i + d.first).at(j + d.second) == map.at(i).at(j) + 1)
        {
            res += search(i + d.first, j + d.second, useMem);
        }
    }
    return res;
}