#include "Day2.h"

void Day2::solve1()
{
    int ans = 0;
    while (readLine())
    {
        std::vector<int> rep;
        splitString(line, rep);

        if (test(rep))
        {
            ans++;
        }
    }
    mAns1 = std::to_string(ans);
}

void Day2::solve2()
{
    int ans = 0;
    while (readLine())
    {
        std::vector<int> rep;
        splitString(line, rep);

        for (int i = 0; i < rep.size(); i++)
        {
            std::vector<int> tmp;
            tmp.insert(tmp.end(), rep.begin(), rep.begin()+i);
            tmp.insert(tmp.end(), rep.begin()+i+1, rep.end());
            if (test(tmp))
            {
                ans++;
                break;
            }
        }
    }
    mAns2 = std::to_string(ans);
}

bool Day2::test(std::vector<int> rep)
{
    int fac = (rep.back() > rep.front()) ? 1 : -1;
    for (int i = 0; i < rep.size() - 1; i++)
    {
        int diff = rep.at(i + 1) - rep.at(i);
        if (diff * fac > 3 || diff * fac < 1)
        {
            return false;
        }
    }
    return true;
}