#pragma once
#include <queue>

#include "Day.h"
class Day18 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    Matrix<std::string> map;
    Matrix<int> best;
    void                shortestPath(int i, int j, int steps);
};
