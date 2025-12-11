#include "Day6.h"

void Day6::solve1()
{
    std::vector<std::vector<std::string>> mat;
    readMatrix(mat);
    auto                guardPos = getStartPos(mat);
    std::pair<int, int> guardDir = {-1, 0};

    mat.at(guardPos.first).at(guardPos.second) = "X";

    while (guardPos.first + guardDir.first < mat.size() && guardPos.first + guardDir.first >= 0 &&
           guardPos.second + guardDir.second < mat.at(0).size() &&
           guardPos.second + guardDir.second >= 0)
    {
        // Turn if obstacle ahead
        if (mat.at(guardPos.first + guardDir.first).at(guardPos.second + guardDir.second) == "#")
        {
            turnRight(guardDir);
        }
        // Step forward
        guardPos.first += guardDir.first;
        guardPos.second += guardDir.second;
        // Mark position
        mat.at(guardPos.first).at(guardPos.second) = "X";
    }

    mAns1 = std::to_string(countXs(mat));
}

void Day6::solve2()
{
    std::vector<std::vector<std::string>> mat;
    readMatrix(mat);
    auto                guardPos = getStartPos(mat);
    std::pair<int, int> guardDir = {-1, 0};
    int ans = 0;
    std::cout << "Matrix size: " << mat.size() << "x" << mat.at(0).size() << std::endl;
    for (int i = 0; i < mat.size(); i++)
    {
        if (i%10 == 0)
            std::cout << i << std::endl;
        for (int j = 0; j < mat.size(); j++)
        {
            if ((guardPos.first == i && guardPos.second == j) || (mat.at(i).at(j) == "#"))
            {
                continue;  // can't put obstacle on guard starting pos or if there's already a
                           // obstacle here
            }
            // Put obstacle
            mat.at(i).at(j) = "#";
            // Test
            if (!patrolGuard(mat, guardDir, guardPos))
            {
                ans++;
            }
            // Reset matrix
            mat.at(i).at(j) = ".";
        }
    }
    mAns2 = std::to_string(ans);
}

bool Day6::patrolGuard(
    const std::vector<std::vector<std::string>>& mat,
    std::pair<int, int>                          guardDir,
    std::pair<int, int>                          guardPos)
{
    std::vector<std::vector<std::set<std::pair<int, int>>>> dirs;
    for (int i = 0; i < mat.size(); i++)
    {
        std::vector<std::set<std::pair<int, int>>> tmp;
        for (int j = 0; j < mat.at(0).size(); j++)
        {
            std::set<std::pair<int, int>> s;
            tmp.push_back(s);
        }
        dirs.push_back(tmp);
    }

    int steps = 0;
    while (guardPos.first + guardDir.first < mat.size() && guardPos.first + guardDir.first >= 0 &&
           guardPos.second + guardDir.second < mat.at(0).size() &&
           guardPos.second + guardDir.second >= 0)
    {
        // Map guard dir at current tile
        dirs.at(guardPos.first).at(guardPos.second).insert(guardDir);

        // Turn if obstacle ahead
        while (mat.at(guardPos.first + guardDir.first).at(guardPos.second + guardDir.second) == "#")
        {
            turnRight(guardDir);
            dirs.at(guardPos.first).at(guardPos.second).insert(guardDir);
        }
        // Step forward
        guardPos.first += guardDir.first;
        guardPos.second += guardDir.second;
        
        // Have we been here with this dir before? => loop
        if (dirs.at(guardPos.first).at(guardPos.second).count(guardDir))
        {
            return false;
        }
    }
    return true;
}

void Day6::turnRight(std::pair<int, int>& dir)
{
    if (dir.first == 1)  //{1, 0}
        dir = {0, -1};
    else if (dir.first == -1)  //{-1, 0}
        dir = {0, 1};
    else if (dir.second == 1)  //{0, 1}
        dir = {1, 0};
    else  //{0, -1}
        dir = {-1, 0};
}

std::pair<int, int> Day6::getStartPos(const std::vector<std::vector<std::string>>& mat)
{
    std::pair<int, int> startPos;
    for (int i = 0; i < mat.size(); i++)
    {
        std::vector<std::string> v = mat.at(i);
        auto                     j = std::find(v.begin(), v.end(), "^");
        if (j != v.end())
        {
            return {i, j - v.begin()};
        }
    }
    return {-1, -1};
}

int Day6::countXs(const std::vector<std::vector<std::string>>& mat)
{
    int ans = 0;
    for (auto v : mat)
    {
        ans += std::count(v.begin(), v.end(), "X");
    }
    return ans;
}