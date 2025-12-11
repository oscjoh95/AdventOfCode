#include "Day21.h"

void Day21::solve1()
{
    int ans = 0;
    while (readLine())
    {
        unsigned long long x = 0;
        int f = atoi(line.substr(0, line.size() - 1).c_str());
        line = "A" + line;
        for (int i = 1; i < line.size(); i++)
        {
            x += findShortestPath(
                findMatrix(numpad, line.substr(i - 1, 1)), findMatrix(numpad, line.substr(i, 1)), 3);
        }
        std::cout << line << " " << f << " " << x << std::endl;
        ans += x*f;
    }
    mAns1 = std::to_string(ans);
}

void Day21::solve2()
{
    unsigned long long ans = 0;
    while (readLine())
    {
        unsigned long long x = 0;
        int f = atoi(line.substr(0, line.size() - 1).c_str());
        line = "A" + line;
        for (int i = 1; i < line.size(); i++)
        {
            x += findShortestPath(
                findMatrix(numpad, line.substr(i - 1, 1)), findMatrix(numpad, line.substr(i, 1)), 26);
        }
        std::cout << line << " " << f << " " << x << std::endl;
        ans += x*f;
    }
    mAns2 = std::to_string(ans);
}