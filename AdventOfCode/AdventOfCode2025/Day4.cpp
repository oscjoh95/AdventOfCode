#include "Day4.h"

#include <string>

void Day4::solve1()
{
    unsigned long long  ans = 0;
    Matrix<std::string> mat;
    readMatrix(mat);
    for (int i = 0; i < mat.size(); i++)
    {
        for (int j = 0; j < mat.at(0).size(); j++)
        {
            if (mat[i][j] == "@")
            {
                int rollCount = 0;
                for (const auto d : DIR)
                {
                    int ii = i + d.first;
                    int jj = j + d.second;
                    if (mat.inRange(ii, jj) && mat[ii][jj] == "@")
                    {
                        rollCount++;
                    }
                }
                if (rollCount < 4)
                {
                    ans++;
                }
            }
        }
    }
    mAns1 = std::to_string(ans);
}
void Day4::solve2()
{
    unsigned long long  ans = 0;
    Matrix<std::string> mat;
    readMatrix(mat);

    bool removed = false;
    do
    {
        removed = false;
        for (int i = 0; i < mat.size(); i++)
        {
            for (int j = 0; j < mat.at(0).size(); j++)
            {
                if (mat[i][j] == "@")
                {
                    int rollCount = 0;
                    for (const auto d : DIR)
                    {
                        int ii = i + d.first;
                        int jj = j + d.second;
                        if (mat.inRange(ii, jj) && mat[ii][jj] == "@")
                        {
                            rollCount++;
                        }
                    }
                    if (rollCount < 4)
                    {
                        ans++;
                        removed   = true;
                        mat[i][j] = ".";
                    }
                }
            }
        }
    } while (removed);

    mAns2 = std::to_string(ans);
}