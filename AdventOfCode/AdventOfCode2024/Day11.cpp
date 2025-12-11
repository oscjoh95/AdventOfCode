#include "Day11.h"

void Day11::solve1()
{
    readLine();
    std::vector<int> tmp;
    splitString(line, tmp);
    for (auto stone : tmp)
        stones[stone] += 1;

    for (int i = 0; i < 25; i++)
    {
        blink();
    }
    int ans = 0;
    for (auto x : stones)
    {
        ans += x.second;
    }
    mAns1 = std::to_string(ans);
}

void Day11::solve2()
{
    stones.clear();
    readLine();
    std::vector<int> tmp;
    splitString(line, tmp);
    for (auto stone : tmp)
        stones[stone] += 1;

    for (int i = 0; i < 75; i++)
    {
        blink();
    }
    unsigned long long ans = 0;
    for (auto x : stones)
    {
        if (ans > ans + x.second) throw;
        ans += x.second;
    }
    mAns2 = std::to_string(ans);
}

void Day11::blink()
{
    std::map<unsigned long long, unsigned long long> tmp;
    for (auto p : stones)
    {
        if (p.first == 0)
        {
            tmp[1] += p.second;
        }
        else if (std::to_string(p.first).size() % 2 == 0)
        {
            std::string s = std::to_string(p.first);
            tmp[atoi(s.substr(0, s.size() / 2).c_str())] += p.second;
            tmp[atoi(s.substr(s.size() / 2, s.size() / 2).c_str())] += p.second;
        }
        else
        {
            if (p.first > p.first * 2024) throw;
            tmp[p.first * 2024] += p.second;
        }
    }
    stones = tmp;
}