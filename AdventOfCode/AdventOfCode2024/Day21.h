#pragma once
#include <queue>

#include "Day.h"

typedef struct MemoObj
{
    std::pair<int, int> from;
    std::pair<int, int> to;
    int                 nRobots;

    std::string toString() const
    {
        return std::to_string(from.first) + std::to_string(from.second) + std::to_string(to.first) +
               std::to_string(to.second) + std::to_string(nRobots);
    }
    size_t hash() const { return std::hash<std::string>()(toString()); }
};
typedef struct QObj
{
    int         i;
    int         j;
    std::string pressed;
};

class Day21 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    unsigned long long cheapestRobot(const std::string& presses, int nRobots)
    {
        if (nRobots == 1) return presses.size();

        std::string p = "A" + presses;
        unsigned long long ans = 0;
        for (int i = 1; i < p.size(); i++)
        {
            ans += getShortestDir(
                findMatrix(dirpad, p.substr(i - 1, 1)),
                findMatrix(dirpad, p.substr(i, 1)),
                nRobots);
        }
        return ans;
    }
    unsigned long long
    getShortestDir(std::pair<int, int> start, std::pair<int, int> end, int robots)
    {
        if (memo.find(MemoObj({start, end, robots}).hash()) != memo.end())
            return memo[MemoObj({start, end, robots}).hash()];

        unsigned long long ans = UINT64_MAX;
        std::queue<QObj>   q;
        q.push({start.first, start.second, ""});

        while (!q.empty())
        {
            auto n = q.front();
            q.pop();

            if (n.i == end.first && n.j == end.second)
            {
                auto s = cheapestRobot(n.pressed + "A", robots - 1);
                ans    = std::min(ans, s);
                continue;
            }

            if (n.i == 0 && n.j == 0) continue;

            if (n.i > end.first)
            {
                q.push({n.i - 1, n.j, n.pressed + "^"});
            }
            else if (n.i < end.first)
            {
                q.push({n.i + 1, n.j, n.pressed + "v"});
            }
            if (n.j < end.second)
            {
                q.push({n.i, n.j + 1, n.pressed + ">"});
            }
            else if (n.j > end.second)
            {
                q.push({n.i, n.j - 1, n.pressed + "<"});
            }
        }

        memo[MemoObj({start, end, robots}).hash()] = ans;
        return ans;
    }

    unsigned long long
    findShortestPath(std::pair<int, int> start, std::pair<int, int> end, int nRobots)
    {
        std::queue<QObj> q;
        q.push({start.first, start.second, ""});
        unsigned long long res = UINT64_MAX;

        while (!q.empty())
        {
            auto n = q.front();
            q.pop();
            if (n.i == end.first && n.j == end.second)
            {
                auto r = cheapestRobot(n.pressed + "A", nRobots);
                res    = std::min(res, r);
                continue;
            }
            if (n.i == 3 && n.j == 0) continue;  // Empty key, illegal

            if (n.i < end.first)
            {
                q.push({n.i + 1, n.j, n.pressed + "v"});
            }
            else if (n.i > end.first)
            {
                q.push({n.i - 1, n.j, n.pressed + "^"});
            }
            if (n.j < end.second)
            {
                q.push({n.i, n.j + 1, n.pressed + ">"});
            }
            else if (n.j > end.second)
            {
                q.push({n.i, n.j - 1, n.pressed + "<"});
            }
        }
        return res;
    }
    Matrix<std::string> dirpad = {{"x", "^", "A"}, {"<", "v", ">"}};
    Matrix<std::string> numpad = {
        {"7", "8", "9"},
        {"4", "5", "6"},
        {"1", "2", "3"},
        {"x", "0", "A"}};
    std::map<size_t, unsigned long long> memo;
};