#include "Day13.h"

// 26n + 67m = 12748
// 66n + 21m = 12176
void Day13::solve1()
{
    std::regex         buttonPattern("X\\+([0-9]+)\\,\\sY\\+([0-9]+)");
    std::regex         prizePattern("X\\=([0-9]+)\\,\\sY\\=([0-9]+)");
    unsigned long long ans = 0;
    while (readLine())
    {
        std::smatch m;
        std::regex_search(line, m, buttonPattern);
        unsigned long long a = atoi(m[1].str().c_str());
        unsigned long long b = atoi(m[2].str().c_str());
        readLine();
        std::regex_search(line, m, buttonPattern);
        unsigned long long c = atoi(m[1].str().c_str());
        unsigned long long d = atoi(m[2].str().c_str());
        readLine();
        std::regex_search(line, m, prizePattern);
        unsigned long long X   = atoi(m[1].str().c_str());
        unsigned long long Y   = atoi(m[2].str().c_str());
        auto               sol = sovleEq(a, b, c, d, X, Y);

        // Verify
        // std::cout << sol.first << " " << sol.second << std::endl;
        if (sol.first * a + sol.second * c == X && sol.first * b + sol.second * d == Y)
        {
            if (sol.first <= 100 && sol.second <= 100) ans += (sol.first * 3 + sol.second);
        }
        readLine();  // empty line
    }
    mAns1 = std::to_string(ans);
}

void Day13::solve2()
{
    std::regex         buttonPattern("X\\+([0-9]+)\\,\\sY\\+([0-9]+)");
    std::regex         prizePattern("X\\=([0-9]+)\\,\\sY\\=([0-9]+)");
    unsigned long long ans = 0;
    while (readLine())
    {
        std::smatch m;
        std::regex_search(line, m, buttonPattern);
        unsigned long long a = atoi(m[1].str().c_str());
        unsigned long long b = atoi(m[2].str().c_str());
        readLine();
        std::regex_search(line, m, buttonPattern);
        unsigned long long c = atoi(m[1].str().c_str());
        unsigned long long d = atoi(m[2].str().c_str());
        readLine();
        std::regex_search(line, m, prizePattern);
        unsigned long long X   = atoi(m[1].str().c_str()) + 10000000000000;
        unsigned long long Y   = atoi(m[2].str().c_str()) + 10000000000000;
        auto               sol = sovleEq(a, b, c, d, X, Y);

        // Verify
        // std::cout << sol.first << " " << sol.second << std::endl;
        if (sol.first * a + sol.second * c == X && sol.first * b + sol.second * d == Y)
        {
            if (ans + (sol.first * 3 + sol.second) < ans) throw;
            ans += (sol.first * 3 + sol.second);
        }
        readLine();  // empty line
    }
    mAns2 = std::to_string(ans);
}

// button a: ax by
// button b: cx dy
//
// n*a + m*c = X
// n*b + m*d = Y
// 19426
std::pair<unsigned long long, unsigned long long> Day13::sovleEq(unsigned long long a, unsigned long long b, unsigned long long c, unsigned long long d, unsigned long long X, unsigned long long Y)
{
    // int n = (X / a - (c * Y) / (d * a)) / (1 - (int)((c * b) / (d * a)));
    // int m = (Y - n * b) / d;
    std::vector<double> r1 = {(double)a, (double)c, (double)X};
    std::vector<double> r2 = {(double)b, (double)d, (double)Y};
    /*printVector(r1);
    printVector(r2);
    std::cout << "-------" << std::endl;*/
    for (int i = 0; i < r2.size(); i++)
    {
        r2.at(i) -= ((r1.at(i) * b) / a);
    }
    /*printVector(r1);
    printVector(r2);
    std::cout << "-------" << std::endl;*/
    double f = r2.at(1);
    for (int i = 0; i < r2.size(); i++)
    {
        r2.at(i) = (r2.at(i) / f);
    }
    /*printVector(r1);
    printVector(r2);
    std::cout << "-------" << std::endl;*/
    unsigned long long m = std::round(r2.at(2));

    for (int i = 0; i < r1.size(); i++)
    {
        r1.at(i) /= a;
    }
    /*printVector(r1);
    printVector(r2);
    std::cout << "-------" << std::endl;*/
    f = r1.at(1);
    for (int i = 0; i < r1.size(); i++)
    {
        r1.at(i) -= r2.at(i) * f;
    }
    /*printVector(r1);
    printVector(r2);
    std::cout << "-------" << std::endl;*/
    unsigned long long n = std::round(r1.at(2));
    return {n, m};
}