#include "Day3.h"

#include <string>

template <typename Iter>
Iter findLargest(Iter first, Iter last, int& largest)
{
    largest = -1;
    Iter idx;
    for (Iter it = first; it != last; it++)
    {
        auto curr = *it - '0';
        if (curr > largest)
        {
            largest = curr;
            idx     = it;
        }
    }
    return idx;
}

void Day3::solve1()
{
    unsigned long long ans = 0;

    while (readLine())
    {
        // Find the largest digits
        int  firstDigit  = 0;
        auto idx         = findLargest(line.begin(), line.end() - 1, firstDigit);
        int  secondDigit = 0;
        auto idx2        = findLargest(idx + 1, line.end(), secondDigit);
        ans += firstDigit * 10 + secondDigit;
    }

    mAns1 = std::to_string(ans);
}

void Day3::solve2()
{
    unsigned long long ans = 0;

    while (readLine())
    {
        // Find the largest digits
        auto idx = line.begin();
        for (int i = 0; i < 12; i++)
        {
            int dig = 0;
            idx     = findLargest(idx, line.end() - (11 - i), dig) + 1;
            ans += dig * std::pow(10, 11 - i);
        }
    }

    mAns2 = std::to_string(ans);
}