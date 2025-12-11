#include "Day2.h"

#include <ranges>
#include <string>
void Day2::solve1()
{
    unsigned long long ans = 0;
    readLine();
    std::vector<std::string> ranges;
    splitString(line, ranges, ',');

    for (const auto& range : ranges)
    {
        std::vector<std::string> limits;
        splitString(range, limits, '-');
        std::cout << range << std::endl;
        for (uint64_t i = atoll(limits[0].c_str()); i <= atoll(limits[1].c_str()); i++)
        {
            auto s = std::to_string(i);
            // std::cout <<s << " "<< s.substr(0, s.length()/2) << " " << s.substr(s.length()/2) <<
            // std::endl;
            if (s.substr(0, s.length() / 2) == s.substr(s.length() / 2))
            {
                ans += i;
            }
        }
    }

    mAns1 = std::to_string(ans);
}
void Day2::solve2()
{
    unsigned long long ans = 0;
    readLine();
    std::vector<std::string> ranges;
    splitString(line, ranges, ',');

    for (const auto& range : ranges)
    {
        std::vector<std::string> limits;
        splitString(range, limits, '-');
        std::cout << range << std::endl;
        for (uint64_t i = atoll(limits[0].c_str()); i <= atoll(limits[1].c_str()); i++)
        {
            auto s = std::to_string(i);
            for (int n = 1; n <= s.length() / 2; n++)
            {
                std::string repeated;
                repeated.reserve(s.size() * n);
                for (int j = 0; j < s.length() / n; j++)
                    repeated += s.substr(0, n);
                
                if (repeated == s)
                {
                    std::cout << s << " " << n << " " << repeated << std::endl;
                    ans += i;
                    break;
                }
            }
        }
    }
    mAns2 = std::to_string(ans);
}