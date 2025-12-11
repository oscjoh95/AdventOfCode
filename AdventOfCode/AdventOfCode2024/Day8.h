#pragma once
#include "Day.h"
class Day8 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    std::vector<std::vector<std::string>> mat;
    bool                                  inMatrix(int i, int j);
};
