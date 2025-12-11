#pragma once
#include < queue>

#include "Day.h"
class Day23 : public Day
{
   public:
    void solve1() override;
    void solve2() override;

   private:
    void Bron(std::set<std::string> R, std::set<std::string> P, std::set<std::string> X);
    std::map<std::string, std::vector<std::string>> net;
    std::set<std::vector<std::string>>              comps;
    std::vector<std::string>                        maxNet;
    void                                            findSets(std::string start, int maxSteps);
};
