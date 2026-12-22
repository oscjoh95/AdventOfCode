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
    template<typename T>
    void splitString(std::string s, std::vector<T>& v, char delimiter = ' ')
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
	std::string stringSubtract(const std::string& s1, const std::string& s2)
{
    std::string min = s1, max = s2;
    bool negative = false;

    // Determine which number is larger
    if (s1.length() < s2.length() ||
        (s1.length() == s2.length() && s1 < s2))
    {
        max = s2;
        min = s1;
        negative = true;
    }

    int borrow = 0;
    std::string result = "";

    int i = max.length() - 1;
    int j = min.length() - 1;

    while (i >= 0)
    {
        int digit1 = max[i] - '0';
        int digit2 = j >= 0 ? min[j] - '0' : 0;

        int diff = digit1 - digit2 - borrow;

        borrow = 0;
        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }

        result = (char)(diff + '0') + result;

        --i;
        --j;
    }

    // Remove leading zeros
    auto pos = result.find_first_not_of('0');
    result = pos == std::string::npos ? "0" : result.substr(pos);

    if (negative && result != "0")
        result = "-" + result;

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

struct Point
{
    int64_t i, j;
};

struct Range
{
    Point p1, p2;

    bool contains(Point p) const
    {
        if (p1.i == p2.i)  // Horizontal range
        {
            return p.i == p1.i && std::min(p1.j, p2.j) <= p.j && p.j <= std::max(p1.j, p2.j);
        }
        else if (p1.j == p2.j)  // Vertical range
        {
            return p.j == p1.j && std::min(p1.i, p2.i) <= p.i && p.i <= std::max(p1.i, p2.i);
        }
        else
        {
            throw std::runtime_error("Bad range");
        }
    }

    /*
    ...X....
    ...|....
    ...V....
    .#----#.
    ........
    */
    bool verticalDownLineFromPointCrosses(Point p) const
    {
        if (p1.j == p2.j) return false;  // Vertical range => Vertical line cannot cross

        return std::min(p1.j, p2.j) < p.j && p.j <= std::max(p1.j, p2.j) && p.i < p1.i;
    }
};

struct Polygon
{
    std::vector<Range> ranges;
    Polygon(std::vector<Point> points)
    {
        for (int i = 0; i < points.size(); i++)
        {
            auto t1 = points[i];
            auto t2 = points[(i + 1) % points.size()];
            ranges.push_back({t1, t2});
        }
    }

    bool contains(Point p) const
    {
        // Check if on perimeter
        for (const auto& r : ranges)
        {
            if (r.contains(p)) return true;
        }

        // Check if inside the polygon
        int crosses = 0;
        for (const auto& r : ranges)
        {
            if (r.verticalDownLineFromPointCrosses(p)) crosses++;
        }
        return (crosses % 2 == 1);
    }

    // Too slow
    bool containsRectangle(Point p1, Point p2, Point p3, Point p4) const
    {
        // p1->p2
        for (int i = std::min(p1.i, p2.i); i <= std::max(p1.i, p2.i); i++)
        {
            for (int j = std::min(p1.j, p2.j); j <= std::max(p1.j, p2.j); j++)
            {
                if (!contains(Point(i, j))) return false;
            }
        }
        // p2->p3
        for (int i = std::min(p2.i, p3.i); i <= std::max(p2.i, p3.i); i++)
        {
            for (int j = std::min(p2.j, p3.j); j <= std::max(p2.j, p3.j); j++)
            {
                if (!contains(Point(i, j))) return false;
            }
        }
        // p3->p4
        for (int i = std::min(p3.i, p4.i); i <= std::max(p3.i, p4.i); i++)
        {
            for (int j = std::min(p3.j, p4.j); j <= std::max(p3.j, p4.j); j++)
            {
                if (!contains(Point(i, j))) return false;
            }
        }
        // p4->p1
        for (int i = std::min(p4.i, p1.i); i <= std::max(p4.i, p1.i); i++)
        {
            for (int j = std::min(p4.j, p1.j); j <= std::max(p4.j, p1.j); j++)
            {
                if (!contains(Point(i, j))) return false;
            }
        }
    }
};