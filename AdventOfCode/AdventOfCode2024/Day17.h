#pragma once
#include "Day.h"
class Day17 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    unsigned long long A, B, C = 0;
    std::vector<int> program;
    int pc = 0;
    void execute();
    unsigned long long getOperand(int op);
    std::string output = "";
};
