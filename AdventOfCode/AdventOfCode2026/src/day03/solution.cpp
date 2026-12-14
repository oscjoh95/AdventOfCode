#include "solution.hpp"

#include "common/common.hpp"

std::string solve_part1(std::istream& input)
{
    const auto mat   = readMatrix<char>(input);
    int        count = 0;
    for (int i = 0; i < mat.size(); ++i)
    {
        for (int j = 0; j < mat[0].size(); ++j)
        {
            if (mat[i][j] == '#')
            {
                for (int n = 1; i + n < mat.size() && j + n < mat[0].size(); ++n)
                {
                    if (mat[i + n][j] == '#' && mat[i + n][j + n] == '#' && mat[i][j + n] == '#')
                        ++count;
                }
            }
        }
    }
    return std::to_string(count);
}

int count_rotated_squares(const std::vector<std::vector<char>>& mat, Coord start, int size)
{
    int count = 0;
    for (int rot = 0; rot < size; ++rot)
    {
        if (mat[start.i][start.j + rot] == '#' && mat[start.i + rot][start.j + size] == '#' &&
            mat[start.i + size][start.j + size - rot] == '#' && mat[start.i + size - rot][start.j] == '#')
            ++count;
    }
    return count;
}

std::string solve_part2(std::istream& input)
{
    const auto mat   = readMatrix<char>(input);
    int        count = 0;
    for (int i = 0; i < mat.size(); ++i)
    {
        for (int j = 0; j < mat[0].size(); ++j)
        {
            for (int n = 1; i + n < mat.size() && j + n < mat[0].size(); ++n)
            {
                count += count_rotated_squares(mat, {i, j}, n);
            }
        }
    }
    return std::to_string(count);
}
