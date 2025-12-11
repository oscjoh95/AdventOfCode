#pragma once
#include "Day.h"
#include <regex>

class Day2 :
    public Day
{
public:
    void solve1() override;
    void solve2() override;
    bool test(std::vector<int> rep);
};

