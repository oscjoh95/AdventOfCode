#pragma once
#include <regex>

#include "Day.h"

class Day13 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    std::pair<unsigned long long, unsigned long long> sovleEq(unsigned long long a, unsigned long long b, unsigned long long c, unsigned long long d, unsigned long long X, unsigned long long Y);
};
