#pragma once
#include <queue>
#include <iostream>
#include <fstream>
#include "Day.h"
class Day24 : public Day
{
    struct QObj
    {
        std::string inp1;
        std::string inp2;
        std::string op;
        std::string out;
    };

   public:
    void solve1() override;
    void solve2() override;

   private:
    unsigned long long         calc();
    std::map<std::string, int> wires;
    std::vector<QObj>          gates;
};
