#include "Day16.h"

void Day16::solve1()
{
    readMatrix(map);
    auto start = findMatrix(map, "S");
    auto end   = findMatrix(map, "E");

    for (int i = 0; i < map.size(); i++)
    {
        best.push_back(std::vector<int>(map.at(i).size(), INT_MAX));
    }

    Reindeer r = {start.first, start.second, 'E', 0};

    // Search for finish
    q.push(r);
    while (!q.empty())
    {
        r = q.front();
        simpleSearch(r);
        q.pop();
    }

    mAns1 = std::to_string(best.at(end.first).at(end.second));
}

void Day16::solve2()
{
    map.clear();
    readMatrix(map);
    auto start = findMatrix(map, "S");
    auto end   = findMatrix(map, "E");

    for (int i = 0; i < map.size(); i++)
    {
        best.push_back(std::vector<int>(map.at(i).size(), INT_MAX));
    }

    Reindeer r = {start.first, start.second, 'E', 0};

    // Search for finish
    q.push(r);
    while (!q.empty())
    {
        r = q.front();
        simpleSearch(r);
        q.pop();
    }
    int bestRes = best.at(end.first).at(end.second);

    // Mark best paths
    recSearch(r, end, bestRes);

    int ans = 1;
    for (auto x : map)
        ans += std::count(x.begin(), x.end(), "O");
    for (auto x : map)
        printVector(x);
    mAns2 = std::to_string(ans);
}

void Day16::simpleSearch(Reindeer r)
{
    if (map.at(r.i).at(r.j) == "#") return;
    if (r.score >= best.at(r.i).at(r.j)) return;  // won't be able to achieve better score from here

    best.at(r.i).at(r.j) = r.score;

    switch (r.dir)
    {
        case 'E':
            q.push({r.i, r.j + 1, 'E', r.score + 1});
            q.push({r.i - 1, r.j, 'N', r.score + 1001});
            q.push({r.i + 1, r.j, 'S', r.score + 1001});
            break;
        case 'N':
            q.push({r.i - 1, r.j, 'N', r.score + 1});
            q.push({r.i, r.j + 1, 'E', r.score + 1001});
            q.push({r.i, r.j - 1, 'W', r.score + 1001});
            break;
        case 'W':
            q.push({r.i, r.j - 1, 'W', r.score + 1});
            q.push({r.i - 1, r.j, 'N', r.score + 1001});
            q.push({r.i + 1, r.j, 'S', r.score + 1001});
            break;
        case 'S':
            q.push({r.i + 1, r.j, 'S', r.score + 1});
            q.push({r.i, r.j + 1, 'E', r.score + 1001});
            q.push({r.i, r.j - 1, 'W', r.score + 1001});
            break;
    }
}

bool Day16::recSearch(Reindeer r, std::pair<int, int> end, int bestRes)
{
    if (r.i == end.first && r.j == end.second && r.score == bestRes)
    {
        std::cout << "Finish" << std::endl;
        return true;
        }
    if (map.at(r.i).at(r.j) == "#") return false;
    if (r.score > 3000+ best.at(r.i).at(r.j))
        return false;  // won't be able to achieve better score from here
    if (r.score >= bestRes) return false;

    // best.at(r.i).at(r.j) = r.score;535

    bool s1, s2, s3 = false;
    switch (r.dir)
    {
        case 'E':
            s1 = recSearch({r.i, r.j + 1, 'E', r.score + 1}, end, bestRes);
            s2 = recSearch({r.i - 1, r.j, 'N', r.score + 1001}, end, bestRes);
            s3 = recSearch({r.i + 1, r.j, 'S', r.score + 1001}, end, bestRes);
            if (s1 || s2 || s3)
            {
                map.at(r.i).at(r.j) = "O";
                return true;
            }
            break;
        case 'N':
            s1 = recSearch({r.i - 1, r.j, 'N', r.score + 1}, end, bestRes);
            s2 = recSearch({r.i, r.j + 1, 'E', r.score + 1001}, end, bestRes);
            s3 = recSearch({r.i, r.j - 1, 'W', r.score + 1001}, end, bestRes);
            if (s1 || s2 || s3)
            {
                map.at(r.i).at(r.j) = "O";
                return true;
            }
            break;
        case 'W':
            s1 = recSearch({r.i, r.j - 1, 'W', r.score + 1}, end, bestRes);
            s2 = recSearch({r.i - 1, r.j, 'N', r.score + 1001}, end, bestRes);
            s3 = recSearch({r.i + 1, r.j, 'S', r.score + 1001}, end, bestRes);
            if (s1 || s2 || s3)
            {
                map.at(r.i).at(r.j) = "O";
                return true;
            }
            break;
        case 'S':
            s1 = recSearch({r.i + 1, r.j, 'S', r.score + 1}, end, bestRes);
            s2 = recSearch({r.i, r.j + 1, 'E', r.score + 1001}, end, bestRes);
            s3 = recSearch({r.i, r.j - 1, 'W', r.score + 1001}, end, bestRes);
            if (s1 || s2 || s3)
            {
                map.at(r.i).at(r.j) = "O";
                return true;
            }
            break;
    }
    return false;
}