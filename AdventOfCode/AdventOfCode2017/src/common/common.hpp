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
    bool inRange(int i, int j)
    {
        return i >= 0 && i < this->size() && j >= 0 && j < this[0].size();
    };
};

struct Coord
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
    friend bool operator==(const Coord&, const Coord&) = default;
    Coord&      operator+=(const Coord& rhs)
    {
        i += rhs.i;
        j += rhs.j;
        return *this;
    }
};
inline Coord operator+(const Coord& lhs, const Coord& rhs)
{
    return {lhs.i + rhs.i, lhs.j + rhs.j};
}
template <>
struct std::hash<Coord>
{
    std::size_t operator()(const Coord& c) const noexcept
    {
        std::size_t h1 = std::hash<int>{}(c.i);
        std::size_t h2 = std::hash<int>{}(c.j);

        return h1 ^ (h2 + 0x9e3779b9u + (h1 << 6) + (h1 >> 2));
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

inline std::string read_line(std::istream& stream)
{
    std::string line;
    if (std::getline(stream, line)) return line;
    return {};
};

template <typename T>
T fromChar(char c);

template <>
inline int fromChar<int>(char c)
{
    return c - '0';
}

template <>
inline std::string fromChar<std::string>(char c)
{
    return {1, c};
}

template <typename T>
std::vector<std::vector<T>> readMatrix(std::istream& stream)
{
    std::vector<std::vector<T>> mat;
    while (true)
    {
        std::string line = read_line(stream);
        if (line.empty()) break;
        std::vector<T> row;
        row.reserve(line.size());
        for (char c : line)
        {
            row.push_back(fromChar<T>(c));
        }
        mat.push_back(std::move(row));
    }
    return mat;
}

template <typename T>
T parse_line(std::string_view line);

template <>
inline int parse_line<int>(std::string_view line)
{
    return std::stoi(std::string(line));
}

template <>
inline std::string parse_line<std::string>(std::string_view line)
{
    return std::string(line);
}

template <typename T>
std::vector<T> read_vertical_vector(std::istream& stream)
{
    std::vector<T> vec;

    while (true)
    {
        auto line = read_line(stream);
        if (line.empty()) break;

        vec.push_back(parse_line<T>(line));
    }

    return vec;
}

template <typename T>
std::vector<T> read_horizontal_vector(std::istream& stream)
{
    std::vector<T> vec;

    const auto line = read_line(stream);

    std::istringstream iss(line);
    T                  value;

    while (iss >> value)
    {
        vec.push_back(value);
    }

    return vec;
}

inline std::pair<int, int> findMatrix(const Matrix<std::string>& m, const std::string& s)
{
    for (int i = 0; i < m.size(); i++)
    {
        auto& l   = m.at(i);
        auto  pos = std::ranges::find(l.begin(), l.end(), s);
        if (pos != l.end()) return {i, pos - l.begin()};
    }
    return {-1, -1};
}

template <typename T>
void print_vector(const std::vector<T>& v)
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
        printVector<T>(v);
    }
};

template <typename T>
std::vector<T> splitString(const std::string& s, const char delimiter = ' ')
{
    std::string       tmp;
    std::stringstream ss(s);
    std::vector<T>    v;
    while (std::getline(ss, tmp, delimiter))
    {
        if constexpr (std::same_as<T, std::string>)
        {
            v.push_back(tmp);
        }
        else
        {
            v.push_back(std::stoi(tmp));
        }
    }
    return v;
};

// Constants
const std::vector<Coord> DIR{{0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}, {-1, 0}, {-1, 1}};
const std::vector<std::pair<int, int>> DIAG_DIR{{1, 1}, {1, -1}, {-1, -1}, {-1, 1}};
const std::vector<std::pair<int, int>> VERT_DIR{{0, 1}, {0, -1}, {-1, 0}, {1, 0}};