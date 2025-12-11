#include "Day14.h"

void Day14::solve1()
{
    std::regex pattern("p\\=([0-9\\-]+)\\,([0-9\\-]+)\\sv\\=([0-9\\-]+)\\,([0-9\\-]+)");

    while (readLine())
    {
        std::smatch m;
        std::regex_search(line, m, pattern);
        Robot r = {
            atoi(m[1].str().c_str()),
            atoi(m[2].str().c_str()),
            atoi(m[3].str().c_str()),
            atoi(m[4].str().c_str())};
        robots.push_back(r);
    }
    int w = 101;
    int h = 103;

    moveRobots(100, w, h);
    mAns1 = std::to_string(getSafetyFactor(w, h));
}

void Day14::solve2()
{
    std::regex pattern("p\\=([0-9\\-]+)\\,([0-9\\-]+)\\sv\\=([0-9\\-]+)\\,([0-9\\-]+)");

    while (readLine())
    {
        std::smatch m;
        std::regex_search(line, m, pattern);
        Robot r = {
            atoi(m[1].str().c_str()),
            atoi(m[2].str().c_str()),
            atoi(m[3].str().c_str()),
            atoi(m[4].str().c_str())};
        robots.push_back(r);
    }
    int w = 101;
    int h = 103;
    // moveRobots(100, w, h);
    int seconds = 0;
    while (true)
    {
        moveRobots(1, w, h);
        printRobots(w, h, ++seconds);
        // std::cout << "Seconds elapsed = " << ++seconds << std::endl;
        // std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void Day14::printRobots(int w, int h, int seconds)
{
    std::vector<std::vector<std::string>> t;
    for (int i = 0; i < h; i++)
    {
        t.push_back(std::vector<std::string>(w, "."));
    }

    for (const auto& r : robots)
    {
        t.at(r.y).at(r.x) = "X";
    }

    int chaosFactor = 0;
    for (int i = 1; i < t.size() - 1; i++)
    {
        for (int j = 1; j < t.at(0).size() - 1; j++)
        {
            if (t.at(i).at(j) == "X")
            {
                bool hasNeigh = false;
                for (auto d : DIR)
                {
                    if (t.at(i + d.first).at(j + d.second) == "X")
                    {
                        hasNeigh = true;
                        break;
                    }
                }
                if (!hasNeigh)
                {
                    chaosFactor++;
                }
            }
        }
    }

    // std::cout << chaosFactor << std::endl;
    if (chaosFactor < 350)
    {
        for (const auto& r : t)
        {
            printVector(r);
        }
        std::cout << "Seconds elapsed = " << seconds << std::endl;
        std::cout << "" << std::endl << std::endl;
    }
}

void Day14::moveRobots(int seconds, int w, int h)
{
    for (auto& r : robots)
    {
        r.x = (r.x + r.vx * seconds) % w;
        r.y = (r.y + r.vy * seconds) % h;
        if (r.x < 0) r.x += w;
        if (r.y < 0) r.y += h;
    }
}

int Day14::getSafetyFactor(int w, int h)
{
    std::vector<int> q = {0, 0, 0, 0};
    for (auto r : robots)
    {
        if (r.x < (w - 1) / 2 && r.y < (h - 1) / 2)
        {
            q.at(0)++;
        }
        else if (r.x > (w - 1) / 2 && r.y < (h - 1) / 2)
        {
            q.at(1)++;
        }
        else if (r.x < (w - 1) / 2 && r.y > (h - 1) / 2)
        {
            q.at(2)++;
        }
        else if (r.x > (w - 1) / 2 && r.y > (h - 1) / 2)
        {
            q.at(3)++;
        }
    }
    return q.at(0) * q.at(1) * q.at(2) * q.at(3);
}