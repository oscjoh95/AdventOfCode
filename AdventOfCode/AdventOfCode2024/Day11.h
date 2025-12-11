#pragma once
#include "Day.h"
class Day11 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    std::map<unsigned long long, unsigned long long> stones;
    void                            blink();
};
