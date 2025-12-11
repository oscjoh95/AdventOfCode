#include "Day19.h"

void Day19::solve1()
{
    std::regex pattern("[a-z]+");
    readLine();

    std::smatch m;
    while (std::regex_search(line, m, pattern))
    {
        towels.push_back(m[0]);
        line = m.suffix();
    }
    readLine();  // Empty line

    int ans = 0;
    while (readLine())
    {
        if (naiveMatch(line)) ans += 1;
    }
    mAns1 = std::to_string(ans);
}

void Day19::solve2()
{
    readLine();  // Towel line, We already have these in mem
    readLine();  // Empty line19748919417

    unsigned long long ans = 0;
    while (readLine())
    {
        ans += countMatches(line);
    }
    mAns2 = std::to_string(ans);
}

unsigned long long Day19::countMatches(std::string t)
{
    std::vector<unsigned long long> mem(t.size() + 1, 0);
    mem.at(0) = 1;

    for (int i = 1; i < mem.size(); i++)
    {
        for (auto towel : towels)
        {
            if (towel.size() > i) continue;
            if (t.substr(i - towel.size(), towel.size()) == towel)
            {
                mem.at(i) += mem.at(i - towel.size());
            }
        }
    }

    return mem.back();
}

bool Day19::naiveMatch(std::string t)
{
    if (t.empty()) return true;

    bool res = false;

    for (auto towel : towels)
    {
        if (t.size() >= towel.size() && t.substr(0, towel.size()) == towel)
        {
            res = res || naiveMatch(t.substr(towel.size(), t.size() - towel.size()));
        }
    }
    return res;
}