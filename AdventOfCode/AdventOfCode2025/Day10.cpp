#include "Day10.h"

#include <queue>
#include <string>

struct MachineState
{
    uint16_t state = 0;
    uint64_t cost  = 0;
};

void Day10::solve1()
{
    uint64_t ans = 0;

    while (readLine())
    {
        std::vector<uint16_t>    buttons;
        std::vector<std::string> tmp;
        splitString(line, tmp);

        // Lights
        uint16_t goalState = 0;
        for (auto i = 1; i < tmp[0].size() - 1; i++)
        {
            if (tmp[0][i] == '#') goalState += (1 << (i - 1));
        }

        // Buttons
        for (auto i = 1; i < tmp.size() - 1; i++)
        {
            uint16_t button = 0;
            for (auto j = 1; j < tmp[i].size(); j += 2)
            {
                button += (1 << (tmp[i][j] - '0'));
            }
            buttons.push_back(button);
        }

        std::queue<MachineState> q;
        q.push({0, 0});

        while (q.size())
        {
            auto currState = q.front();
            q.pop();

            if (currState.state == goalState)
            {
                ans += currState.cost;
                break;
            }

            for (auto b : buttons)
            {
                MachineState newState = currState;
                newState.cost++;
                newState.state ^= b;
                q.push(newState);
            }
        }
    }

    mAns1 = std::to_string(ans);
}

std::vector<uint16_t> getCombinations(const std::vector<uint16_t>& buttons, uint16_t goalState)
{
    std::vector<uint16_t> correctCombs;
    for (int i = 0; i < pow(2, buttons.size()); i++)
    {
        uint16_t state = 0;
        for (uint16_t j = 0; j < buttons.size(); j++)
        {
            if ((1 << j) & i)
            {
                state ^= buttons[j];
            }
        }
        if (state == goalState) correctCombs.push_back(i);
    }
    return correctCombs;
}

// recursively find minimum cost
int findMinCost(const std::vector<uint16_t>& buttons, std::vector<uint16_t>& remaining)
{
    // Base case
    int sum = 0;
    for (int x : remaining)
    {
        if (x >= 1000) 
            return -1;
        sum += x;
    }
    if (sum == 0) return 0;

    // Get parity
    uint16_t parity = 0;
    for (int i = 0; i < remaining.size(); i++)
    {
        if (remaining[i] % 2 == 1) parity += (1 << i);
    }

    // Get combinations to reach even parity on all remaining
    auto combs = getCombinations(buttons, parity);
    if (combs.size() == 0) return -1;  // No valid solutions

    // Recurse into each combination
    int minCost = INT_MAX;
    for (auto c : combs)
    {
        // Apply button presses
        int presses = 0;
        for (int i = 0; i < buttons.size(); i++)
        {
            if ((c >> i) & 1)
            {
                presses++;
                for (int j = 0; j < remaining.size(); j++)
                {
                    remaining[j] -= (buttons[i] >> j) & 1;
                }
            }
        }

        // Recurse into half remaining
        for (int i = 0; i < remaining.size(); i++)
            remaining[i] /= 2;
        int m = 2 * findMinCost(buttons, remaining);

        if (m >= 0) minCost = std::min(minCost, presses + m);

        // Reset
        for (int i = 0; i < remaining.size(); i++)
            remaining[i] *= 2;
        for (int i = 0; i < buttons.size(); i++)
        {
            if ((c >> i) & 1)
            {
                for (int j = 0; j < remaining.size(); j++)
                {
                    remaining[j] += (buttons[i] >> j) & 1;
                }
            }
        }
    }
    return minCost;
}

void Day10::solve2()
{
    uint64_t ans = 0;

    while (readLine())
    {
        std::vector<uint16_t>    buttons;
        std::vector<std::string> tmp;
        splitString(line, tmp);

        // Joltage levels
        std::vector<uint16_t> joltageTargets;
        auto                  joltageLevelsString = tmp[tmp.size() - 1];
        splitString(
            joltageLevelsString.substr(1, joltageLevelsString.size() - 2), joltageTargets, ',');

        // Buttons
        for (auto i = 1; i < tmp.size() - 1; i++)
        {
            uint16_t              button = 0;
            std::vector<uint16_t> tmp2;
            auto                  buttonString = tmp[i];
            splitString(buttonString.substr(1, buttonString.size() - 2), tmp2, ',');
            for (auto idx : tmp2)
            {
                button += (1 << idx);
            }
            buttons.push_back(button);
        }

        ans += findMinCost(buttons, joltageTargets);

        std::cout << ans << std::endl;
    }
    mAns2 = std::to_string(ans);
}