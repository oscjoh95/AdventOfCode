#pragma once
#include "Day.h"
class Day6 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    std::pair<int, int> getStartPos(const std::vector<std::vector<std::string>>& mat);
    void                turnRight(std::pair<int, int>& dir);
    int                 countXs(const std::vector<std::vector<std::string>>& mat);
    bool patrolGuard(
        const std::vector<std::vector<std::string>>& mat,
        std::pair<int, int>                         guardDir,
        std::pair<int, int>                          guardPos);
};
