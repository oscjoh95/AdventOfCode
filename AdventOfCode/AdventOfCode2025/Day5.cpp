#include "Day5.h"

#include <string>

void Day5::solve1()
{
    unsigned long long                         ans = 0;
    std::vector<std::pair<uint64_t, uint64_t>> ranges;
    while (readLine() && line != "")
    {
        std::vector<uint64_t> tmp;
        splitString(line, tmp, '-');
        ranges.push_back({tmp[0], tmp[1]});
    }

    while (readLine())
    {
        for (const auto& r : ranges)
        {
            uint64_t id = std::stoll(line);
            if (id >= r.first && id <= r.second)
            {
                ans++;
                break;
            }
        }
    }

    mAns1 = std::to_string(ans);
}
void Day5::solve2()
{
    unsigned long long                         ans = 0;
    std::vector<std::pair<uint64_t, uint64_t>> ranges;
    while (readLine() && line != "")
    {
        std::vector<uint64_t> tmp;
        splitString(line, tmp, '-');
        ranges.push_back({tmp[0], tmp[1]});
    }

    std::sort(ranges.begin(), ranges.end());

    std::vector<std::pair<uint64_t, uint64_t>> mergedRanges;
    for (auto r : ranges)
    {
        if (mergedRanges.empty())
        {
            mergedRanges.push_back(r);
        }
        else if (r.first <= mergedRanges.back().second)
        {
            mergedRanges.back().second = std::max(r.second, mergedRanges.back().second);
        }
        else
        {
        mergedRanges.push_back(r);
        }
    }

    for (auto r : mergedRanges)
    {
        ans += r.second - r.first + 1;
    }

    mAns2 = std::to_string(ans);
}