#include "Day6.h"

#include <string>

void Day6::solve1()
{
    unsigned long long  ans = 0;
    Matrix<std::string> mat;
    while (readLine())
    {
        std::vector<std::string> tmp;
        std::vector<std::string> v;
        splitString(line, tmp);
        for (int i = 0; i < tmp.size(); i++)
            if (tmp.at(i) != "") v.push_back(tmp.at(i));
        mat.push_back(v);
    }

    for (int j = 0; j < mat.at(0).size(); j++)
    {
        std::vector<std::string> problem;
        for (int i = 0; i < mat.size(); i++)
        {
            problem.push_back(mat.at(i).at(j));
        }
        uint64_t sol;
        switch (problem.back()[0])
        {
            case '+':
            {
                sol = 0;
                for (int h = 0; h < problem.size() - 1; h++)
                {
                    sol += std::stoi(problem.at(h));
                }
                break;
            }
            case '*':
            {
                sol = 1;
                for (int h = 0; h < problem.size() - 1; h++)
                {
                    sol *= std::stoi(problem.at(h));
                }
                break;
            }
        }
        ans += sol;
    }

    mAns1 = std::to_string(ans);
}
void Day6::solve2()
{
    unsigned long long  ans = 0;
    Matrix<std::string> mat;
    readMatrix(mat);

    char     op;
    uint64_t sol = 0;
    for (int j = 0; j < mat.at(0).size(); j++)
    {
        // Read column
        std::string num;
        for (int i = 0; i < mat.size() - 1; i++)
        {
            num.push_back(mat.at(i).at(j)[0]);
        }
        // New problem
        if (mat.at(mat.size() - 1).at(j) != " ")
        {
            std::cout << sol << std::endl;
            ans += sol;
            op  = mat.at(mat.size() - 1).at(j)[0];
            sol = op == '+' ? 0 : 1;
        }
        if (num.find_first_not_of(" ") == num.npos) continue;
        uint64_t number = std::stoi(num);
        if (number != 0)
        {
            if (op == '+')
            {
                std::cout << "+" << number << std::endl;
                sol += number;
            }
            else
            {
                std::cout << "*" << number << std::endl;
                sol *= number;
            }
        }
    }
    ans += sol;
    mAns2 = std::to_string(ans);
}