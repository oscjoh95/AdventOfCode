#pragma once
#include "Day.h"
class Day10 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    std::vector<std::vector<int>> map;
    bool onMap(int i, int j) { return 0 <= i && i < map.size() && 0 <= j && j < map.at(0).size(); };
    int  search(int i, int j, bool useMem);
    std::set<std::pair<int, int>> searched;
};
