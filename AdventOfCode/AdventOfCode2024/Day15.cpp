#include "Day15.h"

void Day15::solve1()
{
    readMatrix(map);
    auto pos = findRobotPos();

    while (readLine())
    {
        for (auto move : line)
        {
            moveRobot(move, pos);
        }
    }
    mAns1 = std::to_string(calcGPS("O"));
}

void Day15::solve2()
{
    map.clear();
    readMatrix(map);
    adjustMap();
    auto pos = findRobotPos();

    while (readLine())
    {
        for (auto move : line)
        {
            if (canMove(move, pos)) pos = moveRec(move, pos);
        }
    }

    mAns2 = std::to_string(calcGPS("["));
}

std::pair<int, int> Day15::moveRec(char move, const std::pair<int, int>& pos)
{
    std::pair<int, int> dir;
    switch (move)
    {
        case '^':
            dir = {-1, 0};
            break;
        case '>':
            dir = {0, 1};
            break;
        case 'v':
            dir = {1, 0};
            break;
        case '<':
            dir = {0, -1};
            break;
        default:
            std::cout << "bad input" << std::endl;
            exit(1);
    }

    if (map.at(pos.first + dir.first).at(pos.second + dir.second) != ".")
    {
        if (move == '^' || move == 'v')
        {
            if (map.at(pos.first + dir.first).at(pos.second + dir.second) == "[")
            {
                moveRec(move, {pos.first + dir.first, pos.second + dir.second});
                moveRec(move, {pos.first + dir.first, pos.second + dir.second + 1});
            }
            else if (map.at(pos.first + dir.first).at(pos.second + dir.second) == "]")
            {
                moveRec(move, {pos.first + dir.first, pos.second + dir.second});
                moveRec(move, {pos.first + dir.first, pos.second + dir.second - 1});
            }
        }
        else
        {
            moveRec(move, {pos.first + dir.first, pos.second + dir.second});
        }
    }
    map.at(pos.first + dir.first).at(pos.second + dir.second) = map.at(pos.first).at(pos.second);
    map.at(pos.first).at(pos.second)                          = ".";
    return {pos.first + dir.first, pos.second + dir.second};
}

bool Day15::canMove(char move, const std::pair<int, int>& pos)
{
    std::pair<int, int> dir;
    switch (move)
    {
        case '^':
            dir = {-1, 0};
            break;
        case '>':
            dir = {0, 1};
            break;
        case 'v':
            dir = {1, 0};
            break;
        case '<':
            dir = {0, -1};
            break;
        default:
            std::cout << "bad input" << std::endl;
            return false;
    }

    if (map.at(pos.first + dir.first).at(pos.second + dir.second) == ".")
        return true;
    else if (map.at(pos.first + dir.first).at(pos.second + dir.second) == "#")
        return false;

    if (move == '^' || move == 'v')
    {
        if (map.at(pos.first + dir.first).at(pos.second + dir.second) == "[")
        {
            return canMove(move, {pos.first + dir.first, pos.second + dir.second}) &&
                   canMove(move, {pos.first + dir.first, pos.second + dir.second + 1});
        }
        else if (map.at(pos.first + dir.first).at(pos.second + dir.second) == "]")
        {
            return canMove(move, {pos.first + dir.first, pos.second + dir.second}) &&
                   canMove(move, {pos.first + dir.first, pos.second + dir.second - 1});
        }
        else
        {
            std::cout << "ERRROROROROR 1" << std::endl;
            exit(1);
        }
    }
    else
    {
        return canMove(move, {pos.first + dir.first, pos.second + dir.second});
    }
}

void Day15::adjustMap()
{
    std::vector<std::vector<std::string>> newMap;
    for (auto l : map)
    {
        newMap.push_back(std::vector<std::string>());
        for (auto c : l)
        {
            if (c == "@")
            {
                newMap.back().push_back("@");
                newMap.back().push_back(".");
            }
            else if (c == "O")
            {
                newMap.back().push_back("[");
                newMap.back().push_back("]");
            }
            else
            {
                newMap.back().push_back(c);
                newMap.back().push_back(c);
            }
        }
    }
    map = newMap;
}

int Day15::calcGPS(std::string crate)
{
    int ans = 0;
    for (int i = 0; i < map.size(); i++)
    {
        for (int j = 0; j < map.at(0).size(); j++)
        {
            if (map.at(i).at(j) == crate)
            {
                ans += 100 * i + j;
            }
        }
    }
    return ans;
}

std::pair<int, int> Day15::findRobotPos()
{
    for (int i = 0; i < map.size(); i++)
    {
        auto pos = std::find(map.at(i).begin(), map.at(i).end(), "@");
        if (pos != map.at(i).end())
        {
            return {i, pos - map.at(i).begin()};
        }
    }
}

bool Day15::moveRobot(char move, std::pair<int, int>& pos)
{
    std::pair<int, int> dir;
    switch (move)
    {
        case '^':
            dir = {-1, 0};
            break;
        case '>':
            dir = {0, 1};
            break;
        case 'v':
            dir = {1, 0};
            break;
        case '<':
            dir = {0, -1};
            break;
        default:
            std::cout << "bad input" << std::endl;
            return false;
    }

    int steps = 0;
    while (map.at(pos.first + dir.first * steps).at(pos.second + dir.second * steps) != ".")
    {
        if (map.at(pos.first + dir.first * steps).at(pos.second + dir.second * steps) == "#")
        {
            return false;
        }
        steps++;
    }
    // Found empty tile at robot pos + dir*steps
    map.at(pos.first + dir.first * steps).at(pos.second + dir.second * steps) = "O";
    map.at(pos.first + dir.first).at(pos.second + dir.second)                 = "@";
    map.at(pos.first).at(pos.second)                                          = ".";
    pos = {pos.first + dir.first, pos.second + dir.second};
    return true;
}
