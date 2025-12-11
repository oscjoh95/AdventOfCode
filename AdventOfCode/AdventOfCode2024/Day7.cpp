#include "Day7.h"

void Day7::solve1()
{
    unsigned long long ans = 0;
    // mAns1 = "0";
    while (readLine())
    {
        std::vector<std::string> tmp;
        std::vector<int>         eq;
        splitString(line, tmp, ':');
        long long testVal = atoll(tmp.at(0).c_str());
        splitString(tmp.at(1).substr(1, tmp.at(1).size() - 1), eq, ' ');

        if (test1(eq, testVal))
        {
            ans += testVal;
            // std::string s = std::to_string(testVal);
            // mAns1 = stringAdd(mAns1, s);
        }
    }
    mAns1 = std::to_string(ans);
}

void Day7::solve2()
{
    mAns2 = "0";
    while (readLine())
    {
        std::vector<std::string> tmp;
        std::vector<int>         eq;
        splitString(line, tmp, ':');
        std::string testVal = tmp.at(0);
        std::cout << testVal << std::endl;
        splitString(tmp.at(1).substr(1, tmp.at(1).size() - 1), eq, ' ');

        if (test2(eq, testVal))
        {
            mAns2 = stringAdd(mAns2, testVal);
        }
    }
    
}

bool Day7::test1(const std::vector<int>& eq, const unsigned long long testVal)
{
    int i = 0;
    while (i < std::pow(2, eq.size() - 1))
    {
        unsigned long long res = eq.at(0);
        unsigned long long tmpRes;
        for (int j = 1; j < eq.size(); j++)
        {
            switch ((i >> (j - 1)) & 1)
            {
                case 0:  // +
                    tmpRes = res;
                    res += eq.at(j);
                    if (tmpRes > res) throw;
                    break;
                case 1:  // *
                    tmpRes = res;
                    res *= eq.at(j);
                    if (tmpRes > res) throw;
                    break;
            }
        }
        if (res == testVal)
        {
            return true;
        }
        i++;
    }
    return false;
}
bool Day7::test2(const std::vector<int>& eq, const std::string testVal)
{
    Perm p(eq.size() - 1, 3);
    
    while (p.inc())
    {
        std::string res = std::to_string(eq.at(0));
        std::vector<int> v = p.getV();
        for (int i = 1; i < eq.size(); i++)
        {
            std::string s = std::to_string(eq.at(i));
            switch(v.at(i - 1))
            {
                case 0: // +
                    res = stringAdd(res, s);
                    break;
                case 1:
                    res = stringMul(res, s);
                    break;
                case 2:
                    res = res + s;
                    break;
            }
        }
        if (res == testVal) return true;
    }
    return false;
}