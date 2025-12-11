#include "Day12.h"

void Day12::solve1()
{
    readMatrix(map);
    for (int i = 0; i < map.size(); i++)
    {
        std::vector<bool> tmp(map.at(i).size(), false);
        seen.push_back(tmp);
    }

    int ans = 0;
    for (int i = 0; i < map.size(); i++)
    {
        for (int j = 0; j < map.at(0).size(); j++)
        {
            if (!seen.at(i).at(j))
            {
                int area = 0;
                int per  = 0;
                costOfRegion(i, j, area, per);
                ans += area * per;
            }
        }
    }
    mAns1 = std::to_string(ans);
}

void Day12::solve2()
{
    map.clear();
    seen.clear();
    readMatrix(map);
    for (int i = 0; i < map.size(); i++)
    {
        std::vector<bool>  tmp(map.at(i).size(), false);
        std::vector<Sides> tmp2(map.at(i).size(), Sides());
        seen.push_back(tmp);
        sideMem.push_back(tmp2);
    }
    // fillSides();
    int ans = 0;
    std::vector<int> s;
    std::vector<int> a;
    for (int i = 0; i < map.size(); i++)
    {
        for (int j = 0; j < map.at(0).size(); j++)
        {
            if (!seen.at(i).at(j))
            {
                int area = 0;
                areaOfRegion(i, j, area);
                //std::cout << map.at(i).at(j) << ": " << area << " " << std::endl;
                a.push_back(area);
            }
        }
    }
    seen.clear();
    for (int i = 0; i < map.size(); i++)
    {
        std::vector<bool> tmp(map.at(i).size(), false);
        seen.push_back(tmp);
    }
    for (int i = 0; i < map.size(); i++)
    {
        for (int j = 0; j < map.at(0).size(); j++)
        {
            if (!seen.at(i).at(j))
            {
                int sides = 0;
                sidesOfRegion(i, j, sides);
                //std::cout << map.at(i).at(j) << ": " << sides << std::endl;
                s.push_back(sides);
            }
        }
    }
    for (int i = 0; i < a.size(); i++)
    {
        ans += a.at(i)*s.at(i);
    }
    mAns2 = std::to_string(ans);
}

void Day12::fillSides()
{
    for (int i = 0; i < map.size(); i++)
    {
        for (int j = 0; j < map.at(0).size(); j++)
        {
            for (auto d : VERT_DIR)
            {
                if (!onMap(i + d.first, j + d.second) ||
                    map.at(i + d.first).at(j + d.second) != map.at(i).at(j))
                {
                    if (d.first == 1)  // S
                    {
                        sideMem.at(i).at(j).South = true;
                    }
                    else if (d.first == -1)  // N
                    {
                        sideMem.at(i).at(j).North = true;
                    }
                    else if (d.second == 1)  // E
                    {
                        sideMem.at(i).at(j).East = true;
                    }
                    else  // W
                    {
                        sideMem.at(i).at(j).West = true;
                    }
                }
            }
        }
    }
}

void Day12::costOfRegion(int i, int j, int& area, int& per)
{
    seen.at(i).at(j) = true;
    area += 1;
    for (auto d : VERT_DIR)
    {
        if (!onMap(i + d.first, j + d.second) ||
            map.at(i + d.first).at(j + d.second) != map.at(i).at(j))
        {
            per += 1;
        }
        else if (!seen.at(i + d.first).at(j + d.second))
        {
            costOfRegion(i + d.first, j + d.second, area, per);
        }
    }
}

void Day12::sidesOfRegion(int i, int j, int& sides)
{
    seen.at(i).at(j) = true;
    for (auto d : VERT_DIR)
    {
        if (!onMap(i + d.first, j + d.second) ||
            map.at(i + d.first).at(j + d.second) != map.at(i).at(j))
        {
            if (d.first == 1 && !sideMem.at(i).at(j).South)  // S
            {
                // Right and left
                int x = 1;
                while (onMap(i, j + x) && map.at(i).at(j) == map.at(i).at(j + x) &&
                       (!onMap(i + 1, j + x) || map.at(i).at(j) != map.at(i + 1).at(j + x)))
                {
                    sideMem.at(i).at(j + x).South = true;
                    x++;
                }
                x = 1;
                while (onMap(i, j - x) && map.at(i).at(j) == map.at(i).at(j - x) &&
                       (!onMap(i + 1, j - x) || map.at(i).at(j) != map.at(i + 1).at(j - x)))
                {
                    sideMem.at(i).at(j - x).South = true;
                    x++;
                }
                sides++;
            }
            else if (d.first == -1 && !sideMem.at(i).at(j).North)  // N
            {
                // Right and left
                int x = 1;
                while (onMap(i, j + x) && map.at(i).at(j) == map.at(i).at(j + x) &&
                       (!onMap(i - 1, j + x) || map.at(i).at(j) != map.at(i - 1).at(j + x)))
                {
                    sideMem.at(i).at(j + x).North = true;
                    x++;
                }
                x = 1;
                while (onMap(i, j - x) && map.at(i).at(j) == map.at(i).at(j - x) &&
                       (!onMap(i - 1, j - x) || map.at(i).at(j) != map.at(i - 1).at(j - x)))
                {
                    sideMem.at(i).at(j - x).North = true;
                    x++;
                }
                sides++;
            }
            else if (d.second == 1 && !sideMem.at(i).at(j).East)  // E
            {
                // Up and Down
                int x = 1;
                while (onMap(i + x, j) && map.at(i).at(j) == map.at(i + x).at(j) &&
                       (!onMap(i + x, j + 1) || map.at(i).at(j) != map.at(i + x).at(j + 1)))
                {
                    sideMem.at(i + x).at(j).East = true;
                    x++;
                }
                x = 1;
                while (onMap(i - x, j) && map.at(i).at(j) == map.at(i - x).at(j) &&
                       (!onMap(i - x, j + 1) || map.at(i).at(j) != map.at(i - x).at(j + 1)))
                {
                    sideMem.at(i - x).at(j).East = true;
                    x++;
                }
                sides++;
            }
            else if (d.second == -1 && !sideMem.at(i).at(j).West)  // W
            {
                // Up and Down
                int x = 1;
                while (onMap(i + x, j) && map.at(i).at(j) == map.at(i + x).at(j) &&
                       (!onMap(i + x, j - 1) || map.at(i).at(j) != map.at(i + x).at(j - 1)))
                {
                    sideMem.at(i + x).at(j).West = true;
                    x++;
                }
                x = 1;
                while (onMap(i - x, j) && map.at(i).at(j) == map.at(i - x).at(j) &&
                       (!onMap(i - x, j - 1) || map.at(i).at(j) != map.at(i - x).at(j - 1)))
                {
                    sideMem.at(i - x).at(j).West = true;
                    x++;
                }
                sides++;
            }
        }
    }
    for (auto d : VERT_DIR)
    {
        if (onMap(i + d.first, j + d.second) && !seen.at(i + d.first).at(j + d.second) &&
            map.at(i + d.first).at(j + d.second) == map.at(i).at(j))
        {
            sidesOfRegion(i + d.first, j + d.second, sides);
        }
    }
}

void Day12::areaOfRegion(int i, int j, int& area)
{
    seen.at(i).at(j) = true;
    area += 1;
    for (auto d : VERT_DIR)
    {
        if (onMap(i + d.first, j + d.second) && !seen.at(i + d.first).at(j + d.second) &&
            map.at(i + d.first).at(j + d.second) == map.at(i).at(j))
        {
            areaOfRegion(i + d.first, j + d.second, area);
        }
    }
}