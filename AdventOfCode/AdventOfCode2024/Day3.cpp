#include "Day3.h"

void Day3::solve1()
{
    int ans = 0;
    readLine();

    std::regex r("mul\\(([0-9]+),([0-9]+)\\)");

    std::sregex_iterator It(line.begin(), line.end(), r);
    std::sregex_iterator End;

    while (It != End)
    {
        auto match = *It;
        ans += atoi(match[1].str().c_str()) * atoi(match[2].str().c_str());
        It++;
    }

    mAns1 = std::to_string(ans);
}

void Day3::solve2()
{

    int ans = 0;
    readLine();

    std::regex r("don\\'t\\(\\)|do\\(\\)|mul\\(([0-9]+),([0-9]+)\\)");

    std::sregex_iterator It(line.begin(), line.end(), r);
    std::sregex_iterator End;

    bool enabled = true;

    while (It != End)
    {
        auto match = *It;
        if (match[0].str() == "do()")
        {
            enabled = true;
        }
        else if (match[0].str() == "don't()")
        {
            enabled = false;
        }
        else if (enabled)
        {
            ans += atoi(match[1].str().c_str()) * atoi(match[2].str().c_str());
        }
        It++;
    }

    mAns2 = std::to_string(ans);
}