#include "Day24.h"

void Day24::solve1()
{
    while (readLine())
    {
        if (line == "") break;
        std::vector<std::string> inp;
        splitString(line, inp, ':');
        wires[inp.at(0)] = atoi(inp.at(1).c_str());
    }

    std::regex pattern(R"(([a-z0-9]+)\s([A-Z]+)\s([a-z0-9]+)\s->\s([a-z0-9]+))");

    std::smatch m;

    std::queue<QObj> q;

    while (readLine())
    {
        std::regex_search(line, m, pattern);
        gates.push_back({m[1], m[3], m[2], m[4]});
        q.push({m[1], m[3], m[2], m[4]});
    }

    while (!q.empty())
    {
        auto v = q.front();
        q.pop();
        if (wires.find(v.inp1) != wires.end() && wires.find(v.inp2) != wires.end())
        {
            if (v.op == "AND")
                wires[v.out] = wires[v.inp1] & wires[v.inp2];
            else if (v.op == "XOR")
                wires[v.out] = wires[v.inp1] ^ wires[v.inp2];
            else if (v.op == "OR")
                wires[v.out] = wires[v.inp1] | wires[v.inp2];
        }
        else
        {
            q.push(v);
        }
    }

    unsigned long long ans = 0;

    for (int x = 99; x >= 0; x--)
    {
        std::string z = "z" + std::to_string(x);
        z.insert(1, 2 - std::to_string(x).size(), '0');

        if (wires.find(z) != wires.end())
        {
            ans = (ans << 1) | wires[z];
        }
    }
    mAns1 = std::to_string(ans);
}

void Day24::solve2()
{
    std::ofstream f;
    f.open("test.txt");

    for (auto g : gates)
    {
        f << g.inp1 + " -> " + g.out << "[label=" << g.op << "]" << std::endl;
        f << g.inp2 + " -> " + g.out << "[label=" << g.op << "]" << std::endl;
        if (((g.inp1.find("x") != std::string::npos && g.inp2.find("y") != std::string::npos) ||
             (g.inp1.find("y") != std::string::npos && g.inp2.find("x") != std::string::npos)) &&
            g.op == "XOR")
        {
            bool faulty = true;
            for (auto g2 : gates)
            {
                if (g2.op == "XOR")
                {
                    if (g2.inp1 == g.out || g2.inp2 == g.out) faulty = false;
                }
            }
            if (faulty) f << g.out + "[color=red]" << std::endl;
        }
        if (g.op == "AND")
        {
            bool faulty = true;
            for (auto g2 : gates)
            {
                if (g2.op == "OR")
                {
                    if (g2.inp1 == g.out || g2.inp2 == g.out) faulty = false;
                }
            }
            if (faulty) f << g.out + "[color=red]" << std::endl;
        }
        if (g.out.find("z") != std::string::npos && g.op != "XOR")
            f << g.out + "[color=red]" << std::endl;
    }

    std::vector<std::string> faulty = {"fkb", "z16", "rqf", "nnr", "rdn", "z31", "rrn", "z37"};
    std::sort(faulty.begin(), faulty.end());
    mAns2 = "";
    for (auto x : faulty)
    {
        mAns2 += x + "," ;
    }
    mAns2 = mAns2.substr(0, mAns2.size() - 1);
   /* for (int i = 0; i < gates.size(); i++)
    {
        if (gates[i].op == "XOR" && gates[i].out == "fkb")
        {
            for (int j = 0; j < gates.size(); j++)
            {
                if (gates[j].op == "OR" && gates[j].out == "z16")
                {
                    gates[]
                }
            }
        }
    }*/
}
/*
tnn OR bss -> z16 83
qsj AND tjk -> z31 99
*/

unsigned long long Day24::calc()
{
    std::queue<QObj> q;

    for (auto x : gates)
    {
        q.push(x);
    }

    while (!q.empty())
    {
        auto v = q.front();
        q.pop();
        if (wires.find(v.inp1) != wires.end() && wires.find(v.inp2) != wires.end())
        {
            if (v.op == "AND")
                wires[v.out] = wires[v.inp1] & wires[v.inp2];
            else if (v.op == "XOR")
                wires[v.out] = wires[v.inp1] ^ wires[v.inp2];
            else if (v.op == "OR")
                wires[v.out] = wires[v.inp1] | wires[v.inp2];
        }
        else
        {
            q.push(v);
        }
    }

    unsigned long long ans = 0;

    for (int x = 99; x >= 0; x--)
    {
        std::string z = "z" + std::to_string(x);
        z.insert(1, 2 - std::to_string(x).size(), '0');

        if (wires.find(z) != wires.end())
        {
            ans = (ans << 1) | wires[z];
        }
    }
    return ans;
}