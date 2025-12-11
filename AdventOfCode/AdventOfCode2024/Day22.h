#pragma once
#include "Day.h"
class Day22 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

    private:
        unsigned long long genSecretNum(int start, int n);
        std::vector<int> genSecretSeq(int start, int n);
        int getProfit(int i, int j, int k, int l, int n);

        const int PRUNE_NUM = 16777216;
        std::vector<std::map<std::vector<int>, int>> m;
        void fillMap(std::vector<int> seq, int n);
};
