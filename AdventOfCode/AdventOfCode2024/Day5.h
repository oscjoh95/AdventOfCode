#pragma once
#include "Day.h"
class Day5 :
    public Day
{
public:
    void solve1() override;
    void solve2() override;

private:
    bool isCorrect(std::vector<int>& manual, std::map<int, std::vector<int>>& ordering);
    void fixManual(std::vector<int>& manual, std::map<int, std::vector<int>>& ordering);
};

