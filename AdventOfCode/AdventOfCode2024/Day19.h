#pragma once
#include <regex>

#include "Day.h"
class Day19 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    unsigned long long       countMatches(std::string t);
    bool                     naiveMatch(std::string t);
    std::vector<std::string> towels;
};
