#pragma once
#include <regex>
#include <thread>

#include "Day.h"

typedef struct Robot
{
    int x  = 0;
    int y  = 0;
    int vx = 0;
    int vy = 0;
};

class Day14 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    void               moveRobots(int seconds, int w, int h);
    void               printRobots(int w, int h, int seconds);
    int                getSafetyFactor(int w, int h);
    std::vector<Robot> robots;
};
