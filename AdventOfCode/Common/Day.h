#pragma once

#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
class Matrix : public std::vector<std::vector<T>>
{
   public:
    Matrix() : std::vector<std::vector<T>>() {};
    bool inRange(int i, int j) { return i >= 0 && i < this->size() && j >= 0 && j < this[0].size(); };
};

typedef struct Coord
{
    int         i = 0;
    int         j = 0;
    friend bool operator<(const Coord& lhs, const Coord& rhs)
    {
        if (lhs.i < rhs.i)
        {
            return true;
        }
        else if (lhs.i == rhs.i)
        {
            if (lhs.j < rhs.j)
            {
                return true;
            }
        }
        return false;
    }
    Coord& operator+=(const Coord& rhs)
    {
        i += rhs.i;
        j += rhs.j;
        return *this;
    }
};

class Perm
{
   public:
    Perm(int n, int alts)
    {
        v       = std::vector<int>(n);
        v.at(0) = -1;  // To be able to call it in a while loop
        mAlts   = alts;
    }
    bool inc()
    {
        // Check if we have reached the end
        int s = 0;
        for (int i = 0; i < v.size(); i++)
        {
            s += v.at(i);
        }
        if (s == v.size() * (mAlts - 1)) return false;

        // Increase
        v.at(0) += 1;
        if (v.at(0) == mAlts)
        {
            v.at(0) = 0;
            int i   = 1;
            while (v.at(i) == mAlts - 1)
            {
                v.at(i) = 0;
                i++;
            }
            v.at(i)++;
        }
        return true;
    };
    std::vector<int> getV() { return v; }

   private:
    std::vector<int> v;
    int              mAlts;
};

class Day
{
   public:
    Day() { refreshInput(); }

    void                refreshInput() { f = std::ifstream("input.txt"); }
    virtual void        solve1() {};
    virtual void        solve2() {};
    virtual std::string getAns1() { return mAns1; };
    virtual std::string getAns2() { return mAns2; };

   protected:
    std::string   mAns1 = "N/A";
    std::string   mAns2 = "N/A";
    std::ifstream f;
    std::string   line;

    // Helper functions
    bool readLine()
    {
        if (std::getline(f, line)) return true;
        return false;
    };

    void readMatrix(std::vector<std::vector<std::string>>& mat)
    {
        while (readLine())
        {
            if (line == "") break;
            std::vector<std::string> tmp;
            for (int i = 0; i < line.size(); i++)
            {
                tmp.push_back(line.substr(i, 1));
            }
            mat.push_back(tmp);
        }
    }

    void readMatrix(std::vector<std::vector<int>>& mat)
    {
        while (readLine())
        {
            std::vector<int> tmp;
            for (int i = 0; i < line.size(); i++)
            {
                tmp.push_back(atoi(line.substr(i, 1).c_str()));
            }
            mat.push_back(tmp);
        }
    }

    std::pair<int, int> findMatrix(Matrix<std::string> m, std::string s)
    {
        for (int i = 0; i < m.size(); i++)
        {
            auto l   = m.at(i);
            auto pos = std::find(l.begin(), l.end(), s);
            if (pos != l.end()) return {i, pos - l.begin()};
        }
        return {-1, -1};
    }

    void splitString(std::string s, std::vector<int>& v, char delimiter = ' ')
    {
        std::string       tmp;
        std::stringstream ss(s);
        v.clear();
        while (std::getline(ss, tmp, delimiter))
        {
            v.push_back(atoi(tmp.c_str()));
        }
    };
    void splitString(std::string s, std::vector<uint64_t>& v, char delimiter = ' ')
    {
        std::string       tmp;
        std::stringstream ss(s);
        while (std::getline(ss, tmp, delimiter))
        {
            v.push_back(std::stoll(tmp));
        }
    };
    void splitString(std::string s, std::vector<std::string>& v, char delimiter = ' ')
    {
        std::string       tmp;
        std::stringstream ss(s);
        while (std::getline(ss, tmp, delimiter))
        {
            v.push_back(tmp);
        }
    };

    template <typename T>
    void printVector(std::vector<T> v)
    {
        for (const auto& e : v)
        {
            std::cout << e << " ";
        }
        std::cout << std::endl;
    };

    template <typename T>
    void printMatrix(Matrix<T> m)
    {
        for (const auto& v : m)
        {
            printVector(v);
        }
    };

    // For big number addition
    std::string stringAdd(std::string& s1, std::string& s2)
    {
        int         carry = 0, sum, i;
        std::string min = s1, max = s2, result = "";
        if (s1.length() > s2.length())
        {
            max = s1;
            min = s2;
        }
        else
        {
            max = s2;
            min = s1;
        }
        for (i = min.length() - 1; i >= 0; i--)
        {
            sum   = min[i] + max[i + max.length() - min.length()] + carry - 2 * '0';
            carry = sum / 10;
            sum %= 10;
            result = (char)(sum + '0') + result;
        }
        i = max.length() - min.length() - 1;
        while (i >= 0)
        {
            sum   = max[i] + carry - '0';
            carry = sum / 10;
            sum %= 10;

            result = (char)(sum + '0') + result;
            i--;
        }
        if (carry != 0)
        {
            result = (char)(carry + '0') + result;
        }
        return result;
    }
    std::string stringMul(std::string num1, std::string num2)
    {
        int len1 = num1.size();
        int len2 = num2.size();
        if (len1 == 0 || len2 == 0) return "0";
        std::vector<int> result(len1 + len2, 0);
        int              i_n1 = 0;
        int              i_n2 = 0;
        for (int i = len1 - 1; i >= 0; i--)
        {
            int carry = 0;
            int n1    = num1[i] - '0';
            i_n2      = 0;
            for (int j = len2 - 1; j >= 0; j--)
            {
                int n2              = num2[j] - '0';
                int sum             = n1 * n2 + result[i_n1 + i_n2] + carry;
                carry               = sum / 10;
                result[i_n1 + i_n2] = sum % 10;
                i_n2++;
            }
            if (carry > 0) result[i_n1 + i_n2] += carry;
            i_n1++;
        }
        int i = result.size() - 1;
        while (i >= 0 && result[i] == 0)
            i--;
        if (i == -1) return "0";
        std::string s = "";
        while (i >= 0)
            s += std::to_string(result[i--]);
        return s;
    }

    // Constants
    const std::vector<std::pair<int, int>>
        DIR{{0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}, {-1, 0}, {-1, 1}};
    const std::vector<std::pair<int, int>> DIAG_DIR{{1, 1}, {1, -1}, {-1, -1}, {-1, 1}};
    const std::vector<std::pair<int, int>> VERT_DIR{{0, 1}, {0, -1}, {-1, 0}, {1, 0}};
};