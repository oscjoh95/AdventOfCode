#include "day12.h"
#include "iostream";

int main()
{
    Day12 day;

    day.solve1();
    day.refreshInput();
    day.solve2();

    std::cout << day.getAns1() << " " << day.getAns2() << std::endl;
}