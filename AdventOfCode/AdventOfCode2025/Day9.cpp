#include "Day9.h"

#include <string>

void Day9::solve1()
{
    int64_t ans = 0;

    std::vector<std::pair<int64_t, int64_t>> redTiles;
    std::vector<int>                         tmp;
    while (readLine())
    {
        splitString(line, tmp, ',');
        redTiles.push_back({tmp[0], tmp[1]});
    }

    int64_t largest = 0;

    for (int i = 0; i < redTiles.size() - 1; i++)
    {
        for (int j = i + 1; j < redTiles.size(); j++)
        {
            largest = std::max(
                largest,
                (abs(redTiles[i].first - redTiles[j].first) + 1) *
                    (abs(redTiles[i].second - redTiles[j].second) + 1));
        }
    }
    ans   = largest;
    mAns1 = std::to_string(ans);
}

bool validateRectangle(const Point t1, const Point t2, const Polygon& polygon)
{
    auto t3 = Point(t1.i, t2.j);
    auto t4 = Point(t2.i, t1.j);

    return polygon.containsRectangle(t1, t3, t2, t4);
}

void Day9::solve2()
{
    unsigned long long ans = 0;

    std::vector<Point> redTiles;
    std::vector<int>   tmp;

    while (readLine())
    {
        splitString(line, tmp, ',');
        redTiles.push_back({tmp[1], tmp[0]});
    }

    Polygon polygon(redTiles);

    // Validate rectangles
    int64_t largest = 0;
    for (int i = 0; i < redTiles.size() - 1; i++)
    {
        for (int j = i + 1; j < redTiles.size(); j++)
        {
            auto    t1 = redTiles[i];
            auto    t2 = redTiles[j];
            bool    valid = true;
            for (const auto t : redTiles)
            {
                if (std::min(t1.i, t2.i) < t.i && t.i < std::max(t1.i, t2.i) && std::min(t1.j, t2.j) < t.j && t.j < std::max(t1.j, t2.j))
                {
                    valid = false;
                    break;
                }
            }
            if (valid && validateRectangle(t1, t2, polygon))
            {
                largest = std::max(largest, (abs(t1.i - t2.i) + 1) * (abs(t1.j - t2.j) + 1));
            }
        }
        std::cout << (i + 1) * redTiles.size() << "/" << redTiles.size() * redTiles.size() << std::endl;
    }
    ans   = largest;
    mAns2 = std::to_string(ans);
}