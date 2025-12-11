#pragma once
#include "Day.h"
class Day25 : public Day
{
   public:
    void solve1() override;
    // void solve2() override;

   private:
    Matrix<int>      locks;
    Matrix<int>      keys;
    std::vector<int> getHeights(Matrix<std::string> m);
    bool             test(const std::vector<int>& lock, const std::vector<int>& key);
};
