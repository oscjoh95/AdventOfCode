#include "Day5.h"

void Day5::solve1()
{
    // Ordering rules input
    std::map<int, std::vector<int>> ordering;
    while (readLine())
    {
        if (line.empty())
            break;
        std::vector<int> tmp;
        splitString(line, tmp, '|');
        ordering[tmp.at(0)].push_back(tmp.at(1));
    }
    // Manuals input
    std::vector<int> manual;
    int ans = 0;
    while (readLine())
    {
        manual.clear();
        splitString(line, manual, ',');
        if (isCorrect(manual, ordering))
            ans += manual.at(static_cast<int>(manual.size() / 2));
    }

    mAns1 = std::to_string(ans);
}

void Day5::solve2()
{
    // Ordering rules input
    std::map<int, std::vector<int>> ordering;
    while (readLine())
    {
        if (line.empty())
            break;
        std::vector<int> tmp;
        splitString(line, tmp, '|');
        ordering[tmp.at(0)].push_back(tmp.at(1));
    }
    // Manuals input
    std::vector<int> manual;
    int ans = 0;
    while (readLine())
    {
        manual.clear();
        splitString(line, manual, ',');
        if (!isCorrect(manual, ordering))
        {
            printVector(manual);
            fixManual(manual, ordering);
            printVector(manual);
            ans += manual.at(static_cast<int>(manual.size() / 2));
        }
    }

    mAns2 = std::to_string(ans);
}

bool Day5::isCorrect(std::vector<int>& manual, std::map<int, std::vector<int>>& ordering)
{
    std::set<int> seen;
    for (auto page : manual)
    {
        for (auto p : ordering[page])
        {
            if (seen.count(p) > 0)
                return false;
        }
        seen.insert(page);
    }
    return true;
}

void Day5::fixManual(std::vector<int>& manual, std::map<int, std::vector<int>>& ordering)
{
    std::set<int> seen;
    int i = 0;
    while (i < manual.size())
    {
        int page = manual.at(i);
        std::set<int> before;
        for (auto p : ordering[page])
        {
            if (seen.count(p) > 0)
                before.insert(p);
        }
        seen.insert(page);

        // Find correct index for page
        int j = i;
        while (j >= 0)
        {
            before.erase(manual.at(j));
            if (before.empty())
            {
                break; // j is the correct index
            }
            j--;
        }
        // Move page
        manual.erase(manual.begin() + i, manual.begin() + i+1);
        manual.insert(manual.begin() + j, page);
        i++;
    }
}