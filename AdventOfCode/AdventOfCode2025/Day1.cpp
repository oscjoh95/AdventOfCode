#include "Day1.h"
void Day1::solve1()
{
    int ans = 0;
    int pos = 50;
    while (readLine())
    {
        pos = (pos + (atoi(line.substr(1).c_str()) * ((line.at(0) == 'R') ? 1 : -1)) + 100) % 100;
        if (pos == 0)
        {
            ans++;
        }
    }
    mAns1 = std::to_string(ans);
}
void Day1::solve2()
{
    int ans = 0;
    int pos = 50;
    while (readLine())
    {
        int lastPos = pos;
        if (line.at(0) == 'R')
        {
            pos = pos + atoi(line.substr(1).c_str());
            ans += pos / 100;
        }
        else
        {
            pos = pos - atoi(line.substr(1).c_str());
            if (pos <= 0)
            {
                if (lastPos != 0)
                {
                    ans += 1 - pos / 100;
                }
                else
                {
                    ans -= pos / 100;
                }
            }
        }
        pos = (pos + 10000) % 100;
    }
    mAns2 = std::to_string(ans);
}