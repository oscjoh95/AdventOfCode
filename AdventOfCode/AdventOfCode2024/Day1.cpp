#include "Day1.h"

void Day1::solve1()
{
    std::ifstream f("input.txt");

    std::vector<int> l1, l2;
    std::string line;
    while (std::getline(f, line))
    {
        l1.push_back(atoi(line.substr(0, line.find(" ")).c_str()));
        l2.push_back(atoi(line.substr(line.find(" "), line.length()).c_str()));
    }
    std::sort(l1.begin(), l1.end());
    std::sort(l2.begin(), l2.end());

    int ans = 0;
    for (int i = 0; i < l1.size(); i++)
    {
        ans += std::abs(l1.at(i) - l2.at(i));
    }
    mAns1 = std::to_string(ans);
}
void Day1::solve2()
{
    std::ifstream f("input.txt");

    std::vector<int> l1, l2;
    std::string line;
    std::map<int, int> freq;

    while (std::getline(f, line))
    {
        l1.push_back(atoi(line.substr(0, line.find(" ")).c_str()));
        int n = atoi(line.substr(line.find(" "), line.length()).c_str());
        freq[n] += 1;
    }


    int ans = 0;
    for (int i = 0; i < l1.size(); i++)
    {
        ans += l1.at(i) * freq[l1.at(i)];
    }
    mAns2 = std::to_string(ans);
}
