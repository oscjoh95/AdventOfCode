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

struct Point
{
    int64_t i, j;
};

std::ostream& operator<<(std::ostream& os, const Point& p)
{
    return os << "Point(" << p.i << ", " << p.j << ")";
}

struct Range
{
    Point p1, p2;

    bool contains(Point p) const
    {
        if (p1.i == p2.i)  // Horizontal range
        {
            return p.i == p1.i && std::min(p1.j, p2.j) <= p.j && p.j <= std::max(p1.j, p2.j);
        }
        else if (p1.j == p2.j)  // Vertical range
        {
            return p.j == p1.j && std::min(p1.i, p2.i) <= p.i && p.i <= std::max(p1.i, p2.i);
        }
        else
        {
            throw std::runtime_error("Bad range");
        }
    }

    /*
    ...X....
    ...|....
    ...V....
    .#----#.
    ........
    */
    bool verticalDownLineFromPointCrosses(Point p) const
    {
        if (p1.j == p2.j) return false;  // Vertical range => Vertical line cannot cross

        return std::min(p1.j, p2.j) < p.j && p.j <= std::max(p1.j, p2.j) && p.i < p1.i;
    }
};

struct Polygon
{
    std::vector<Range> ranges;
    Polygon(std::vector<Point> points)
    {
        for (int i = 0; i < points.size(); i++)
        {
            auto t1 = points[i];
            auto t2 = points[(i + 1) % points.size()];
            ranges.push_back({t1, t2});
        }
    }

    bool contains(Point p) const
    {
        // Check if on perimeter
        for (const auto& r : ranges)
        {
            if (r.contains(p)) return true;
        }

        // Check if inside the polygon
        int crosses = 0;
        for (const auto& r : ranges)
        {
            if (r.verticalDownLineFromPointCrosses(p)) crosses++;
        }
        return (crosses % 2 == 1);
    }

    // Too slow
    bool containsRectangle(Point p1, Point p2, Point p3, Point p4) const
    {
        // p1->p2
        for (int i = std::min(p1.i, p2.i); i <= std::max(p1.i, p2.i); i++)
        {
            for (int j = std::min(p1.j, p2.j); j <= std::max(p1.j, p2.j); j++)
            {
                if (!contains(Point(i, j))) return false;
            }
        }
        // p2->p3
        for (int i = std::min(p2.i, p3.i); i <= std::max(p2.i, p3.i); i++)
        {
            for (int j = std::min(p2.j, p3.j); j <= std::max(p2.j, p3.j); j++)
            {
                if (!contains(Point(i, j))) return false;
            }
        }
        // p3->p4
        for (int i = std::min(p3.i, p4.i); i <= std::max(p3.i, p4.i); i++)
        {
            for (int j = std::min(p3.j, p4.j); j <= std::max(p3.j, p4.j); j++)
            {
                if (!contains(Point(i, j))) return false;
            }
        }
        // p4->p1
        for (int i = std::min(p4.i, p1.i); i <= std::max(p4.i, p1.i); i++)
        {
            for (int j = std::min(p4.j, p1.j); j <= std::max(p4.j, p1.j); j++)
            {
                if (!contains(Point(i, j))) return false;
            }
        }
    }
};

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

    // DEBUG START
    /*Matrix<std::string> grid;
    for (size_t i = 0; i < 20; i++)
    {
        std::vector<std::string> tmp;
        for (size_t j = 0; j < 20; j++)
        {
            if (polygon.contains(Point(i, j)))
                tmp.push_back("X");
            else
                tmp.push_back(".");
        }
        grid.push_back(tmp);
    }

    for (const auto& tile : redTiles)
    {
        grid[tile.i][tile.j] = "#";
    }
    printMatrix(grid);
    return;*/
    // DEBUG END

    // Validate rectangles
    int64_t largest = 0;
    for (int i = 0; i < redTiles.size() - 1; i++)
    {
        for (int j = i + 1; j < redTiles.size(); j++)
        {
            if (validateRectangle(redTiles[i], redTiles[j], polygon))
            {
                auto t1 = redTiles[i];
                auto t2 = redTiles[j];
                largest = std::max(largest, (abs(t1.i - t2.i) + 1) * (abs(t1.j - t2.j) + 1));
                // std::cout << t1.i << " " << t1.j << " " << t2.i << " " << t2.j << std::endl; //
                //  DEBUG
            }
        }
        std::cout << i * redTiles.size() << "/" << redTiles.size() * redTiles.size()
                          << std::endl;
    }
    ans   = largest;
    mAns2 = std::to_string(ans);
}