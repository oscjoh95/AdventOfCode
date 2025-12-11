#pragma once
#include "Day.h"

class Day7 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    bool test1(const std::vector<int>& eq, const unsigned long long testVal);
    bool test2(const std::vector<int>& eq, const std::string testVal);
};
