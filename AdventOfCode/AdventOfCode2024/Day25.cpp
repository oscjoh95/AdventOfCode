#include "Day25.h"

void Day25::solve1()
{
    Matrix<std::string> m;
    while (true)
    {
        m.clear();
        readMatrix(m);
        if (m.empty()) break;

        if (m.at(0).at(0) == "#")  // Lock
        {
            locks.push_back(getHeights(m));
        }
        else
        {
            keys.push_back(getHeights(m));
        }
    }
    long ans = 0;
    for (const auto& key : keys)
    {
        for (const auto& lock : locks)
        {
            if (test(lock, key)) ans++;
        }
    }
    mAns1 = std::to_string(ans);
}

bool Day25::test(const std::vector<int>& lock, const std::vector<int>& key)
{
    for (int i = 0; i < lock.size(); i++)
    {
        if (lock.at(i) + key.at(i) > 7) return false;
    }
    return true;
}

std::vector<int> Day25::getHeights(Matrix<std::string> m)
{
    std::vector<int> res(m.at(0).size(), 0);
    for (int i = 0; i < m.size(); i++)
    {
        for (int j = 0; j < m.at(0).size(); j++)
        {
            if (m.at(i).at(j) == "#") res.at(j)++;
        }
    }
    return res;
}