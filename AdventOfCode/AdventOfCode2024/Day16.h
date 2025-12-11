#pragma once
#include <queue>

#include "Day.h"

typedef struct Reindeer
{
    int  i;
    int  j;
    char dir;
    int  score;
};
class Day16 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    Matrix<std::string>  map;
    Matrix<int>          best;
    std::queue<Reindeer> q;
    void                 simpleSearch(Reindeer r);
    bool                 recSearch(Reindeer r, std::pair<int, int> end, int bestRes);
};
