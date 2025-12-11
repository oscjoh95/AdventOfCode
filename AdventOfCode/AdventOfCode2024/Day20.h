#pragma once
#include <queue>

#include "Day.h"
class Day20 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    Matrix<std::string>                                              map;
    Matrix<int>                                                      best;
    void                                                             fillBest();
    std::pair<int, int>                                              start;
    std::pair<int, int>                                              end;
    std::vector<std::pair<std::pair<int, int>, std::pair<int, int>>> shortcuts;
    void findShortcuts(std::pair<int, int> start, int minTimeSave);
};
