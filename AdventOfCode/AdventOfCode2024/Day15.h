#pragma once
#include "Day.h"
class Day15 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    std::pair<int, int>                   moveRec(char move, const std::pair<int, int>& pos);
    void                                  adjustMap();
    int                                   calcGPS(std::string crate);
    std::pair<int, int>                   findRobotPos();
    bool                                  moveRobot(char move, std::pair<int, int>& pos);
    bool                                  canMove(char move, const std::pair<int, int>& pos);
    std::vector<std::vector<std::string>> map;
};
