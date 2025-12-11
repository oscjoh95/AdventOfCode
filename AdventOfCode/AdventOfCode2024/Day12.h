#pragma once
#include "Day.h"
class Day12 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    typedef struct Sides
    {
        bool North = false;
        bool East  = false;
        bool South = false;
        bool West  = false;
    };
    std::vector<std::vector<std::string>> map;
    std::vector<std::vector<bool>>        seen;
    std::vector<std::vector<Sides>>       sideMem;
    void                                  costOfRegion(int i, int j, int& area, int& per);
    void                                  areaOfRegion(int i, int j, int& area);
    void                                  sidesOfRegion(int i, int j, int& sides);
    bool onMap(int i, int j) { return 0 <= i && i < map.size() && 0 <= j && j < map.at(0).size(); };
    void fillSides();
};
