#include "Day4.h"

void Day4::solve1()
{
    std::vector<std::vector<std::string>> mat;

    readMatrix(mat);
    int ans = 0;

    for (int i = 0; i < mat.size(); i++)
    {
        for (int j = 0; j < mat[0].size(); j++)
        {
            for (auto d : DIR)
            {
                if (i + d.first * 3 < mat.size() && j + d.second * 3 < mat[0].size())
                {
                    std::string s = "";
                    for (int x = 0; x < 4; x++)
                    {
                        s += mat[i + d.first * x][j + d.second * x];
                    }
                    if (s == "XMAS")
                    {
                        ans++;
                    }
                }
            }
        }
    }

    mAns1 = std::to_string(ans);
}

void Day4::solve2()
{
    std::vector<std::vector<std::string>> mat;

    readMatrix(mat);
    int ans = 0;

    for (int i = 0; i < mat.size(); i++)
    {
        for (int j = 0; j < mat[0].size(); j++)
        {
            for (auto d : DIAG_DIR)
            {
                if (i + d.first * 2 < mat.size() && j + d.second * 2 < mat[0].size())
                {
                    std::string s = "";
                    for (int x = 0; x < 3; x++)
                    {
                        s += mat[i + d.first * x][j + d.second * x];
                    }
                    if (s == "MAS")
                    {
                        std::string c1 = mat[i + d.first * 2][j];
                        std::string c2 = mat[i][j + d.second * 2];
                        if ((c1 == "M" && c2 == "S") || (c1 == "S" && c2 == "M"))
                        {
                            ans++;
                        }
                    }
                }
            }
        }
    }

    mAns2 = std::to_string(ans/2); // because we find each X-MAS twice
}