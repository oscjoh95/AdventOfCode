#pragma once
#include "Day.h"
class Day9 : public Day
{
   public:
    void solve1() override;
    void solve2() override;
   private:
       std::vector<int> drive;
       int findNextFreeBlock(int& i);
       int findNextBlock(int& j);
       std::set<int> movedIds;
};
