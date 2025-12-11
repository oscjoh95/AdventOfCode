#include "Day23.h"

void Day23::solve1()
{
    while (readLine())
    {
        std::vector<std::string> v;
        splitString(line, v, '-');

        net[v.at(0)].push_back(v.at(1));
        net[v.at(1)].push_back(v.at(0));
    }
    for (auto x : net)
    {
        if (x.first.at(0) == 't')
        {
            findSets(x.first, 3);
        }
    }
    mAns1 = std::to_string(comps.size());
}

void Day23::solve2()
{
    std::set<std::string> R, P, X;
    for (auto x : net)
        P.insert(x.first);
    Bron(R, P, X);
    std::sort(maxNet.begin(), maxNet.end());
    mAns2 = "";
    for (auto n : maxNet)
    {
        mAns2 += n + ",";
    }
    mAns2 = mAns2.substr(0, mAns2.size()-1);
}

void Day23::Bron(std::set<std::string> R, std::set<std::string> P, std::set<std::string> X)
{
    if (P.size() == 0 && X.size() == 0)
    {
        if (R.size() > maxNet.size())
        {
            maxNet.clear();
            for (auto n : R)
            {
                maxNet.push_back(n);
                std::cout << n << ",";
            }
            std::cout << std::endl;

        }
    }
    auto pp = P;
    for (auto n : pp)
    {
        std::set<std::string> r = R;
        std::set<std::string> p;
        std::set<std::string> x;
        r.insert(n);
        for (auto s : net[n])
        {
            if (P.find(s) != P.end()) p.insert(s);
            if (X.find(s) != X.end()) x.insert(s);
        }
        Bron(r, p, x);
        P.erase(n);
        X.insert(n);
    }
}

void Day23::findSets(std::string start, int maxSteps)
{
    struct Visit
    {
        std::string              node;
        int                      steps;
        std::vector<std::string> nodes;
    };

    std::queue<Visit> q;

    q.push({start, 0, {}});

    while (!q.empty())
    {
        auto v = q.front();
        q.pop();
        v.nodes.push_back(v.node);
        if (v.steps == maxSteps)
        {
            if (v.node == start)
            {
                v.nodes.pop_back();
                std::sort(v.nodes.begin(), v.nodes.end());
                comps.insert(v.nodes);
            }
            continue;
        }

        for (auto x : net[v.node])
        {
            q.push({x, v.steps + 1, v.nodes});
        }
    }
}
