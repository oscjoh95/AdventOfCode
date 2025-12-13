#include "day10.h"
#include "iostream";

int main()
{
    Day10 day;

    day.solve1();
    day.refreshInput();
    day.solve2();

    std::cout << day.getAns1() << " " << day.getAns2() << std::endl;
}