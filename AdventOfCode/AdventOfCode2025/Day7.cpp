#include "Day7.h"

#include <string>

void Day7::solve1()
{
    unsigned long long ans = 0;

    Matrix<std::string> mat;
    readMatrix(mat);

    auto startCoord                          = findMatrix(mat, "S");
    mat[startCoord.first][startCoord.second] = "|";
    startCoord.first += 1;

    std::vector<std::pair<int, int>> q;
    q.push_back(startCoord);

    while (q.size())
    {
        // pop
        auto curr = q.back();
        q.pop_back();

        if (mat.inRange(curr.first, curr.second))
        {
            if (mat[curr.first][curr.second] == "^")
            {
                ans++;
                q.push_back({curr.first, curr.second - 1});
                q.push_back({curr.first, curr.second + 1});
            }
            else if (mat[curr.first][curr.second] == ".")
            {
                q.push_back({curr.first + 1, curr.second});
            }
            mat[curr.first][curr.second] = "|";
        }
    }

    mAns1 = std::to_string(ans);
}

struct Particle
{
    int i;
    int j;
    uint64_t timelines = 0;

    bool operator<(const Particle& rhs) const
    {
        return i < rhs.i;
    }
};

void addParticle(std::vector<Particle>& q, Particle p)
{
    for (int i = 0; i < q.size(); i++)
    {
        if (q[i].i == p.i && q[i].j == p.j)
        {
            q[i].timelines += p.timelines;
            return;
        }
    }
    q.push_back(p);
}

void Day7::solve2()
{
    unsigned long long  ans = 0;
    Matrix<std::string> mat;
    readMatrix(mat);

    auto startCoord                          = findMatrix(mat, "S");
    mat[startCoord.first][startCoord.second] = "|";
    startCoord.first += 1;

    std::vector<Particle> q;
    q.push_back(Particle(startCoord.first, startCoord.second, 1));

    while (q.size())
    {
        // pop
        std::sort(q.begin(), q.end());
        auto curr = q.front();
        q.erase(q.begin());

        if (mat.inRange(curr.i, curr.j))
        {
            
            if (mat[curr.i][curr.j] == "^")
            {
                addParticle(q, {curr.i, curr.j - 1, curr.timelines});
                addParticle(q, {curr.i, curr.j + 1, curr.timelines});
            }
            else
            {
                addParticle(q, {curr.i + 1, curr.j, curr.timelines});
                
            }
            mat[curr.i][curr.j] = std::to_string(curr.timelines);
        }
        else if (curr.i == mat.size())
        {
            ans += curr.timelines;
        }
    }
    for (auto row : mat)
    {
    printVector(row);
    }
    mAns2 = std::to_string(ans);
}