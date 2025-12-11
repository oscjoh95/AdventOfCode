#include "Day22.h"

void Day22::solve1()
{
    unsigned long long ans = 0;
    while (readLine())
    {
        int secretNum = atoi(line.c_str());
        ans += genSecretNum(secretNum, 2000);
    }
    mAns1 = std::to_string(ans);
}

void Day22::solve2()
{
    int                           ans = 0;
    std::vector<std::vector<int>> sequences;
    while (readLine())
    {
        int secretNum = atoi(line.c_str());
        sequences.push_back(genSecretSeq(secretNum, 2000));
        m.push_back(std::map<std::vector<int>, int>());
        fillMap(sequences.back(), sequences.size() - 1);
    }
    
    for (int i = -9; i < 10; i++)
    {
        std::cout << i << std::endl;
        for (int j = -9; j < 10; j++)
        {
            for (int k = -9; k < 10; k++)
            {
                for (int l = -9; l < 10; l++)
                {
                    int res = 0;
                    for (int n = 0; n < sequences.size(); n++)
                    {
                        res += getProfit(i, j, k, l, n);
                    }
                    if (res > ans) std::cout << i << j << k << l << std::endl;
                    ans = std::max(ans, res);
                }
            }
        }
    }

    mAns2 = std::to_string(ans);
}

void Day22::fillMap(std::vector<int> seq, int n)
{
    for (int x = 1; x < seq.size() - 3; x++)
    {
        if (m.at(n).find(
                {seq.at(x) - seq.at(x - 1),
                 seq.at(x + 1) - seq.at(x),
                 seq.at(x + 2) - seq.at(x + 1),
                 seq.at(x + 3) - seq.at(x + 2)}) == m.at(n).end())
        {
            m.at(n)[{
                seq.at(x) - seq.at(x - 1),
                seq.at(x + 1) - seq.at(x),
                seq.at(x + 2) - seq.at(x + 1),
                seq.at(x + 3) - seq.at(x + 2)}] = seq.at(x + 3);
        }
    }
}

int Day22::getProfit(int i, int j, int k, int l, int n)
{
    if (m.at(n).find({i, j, k, l}) != m.at(n).end())
    {
        return m.at(n)[{i, j, k, l}];
    }
    return 0;
}

unsigned long long Day22::genSecretNum(int start, int n)
{
    unsigned long long secretNum = start;
    for (int i = 0; i < n; i++)
    {
        // Step 1
        secretNum ^= secretNum * 64;
        secretNum = secretNum % PRUNE_NUM;
        // Step 2
        secretNum ^= static_cast<unsigned long long>(secretNum / 32);
        secretNum = secretNum % PRUNE_NUM;
        // Step 3
        secretNum ^= secretNum * 2048;
        secretNum = secretNum % PRUNE_NUM;
    }
    return secretNum;
}

std::vector<int> Day22::genSecretSeq(int start, int n)
{
    std::vector<int>   seq;
    unsigned long long secretNum = start;
    for (int i = 0; i < n; i++)
    {
        // Step 1
        secretNum ^= secretNum * 64;
        secretNum = secretNum % PRUNE_NUM;
        // Step 2
        secretNum ^= static_cast<unsigned long long>(secretNum / 32);
        secretNum = secretNum % PRUNE_NUM;
        // Step 3
        secretNum ^= secretNum * 2048;
        secretNum = secretNum % PRUNE_NUM;
        seq.push_back((secretNum % 10));
    }
    return seq;
}