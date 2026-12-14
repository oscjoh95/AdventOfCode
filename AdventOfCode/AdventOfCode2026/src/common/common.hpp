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
    Matrix(int i, int j, T val) : std::vector<std::vector<T>>(i, std::vector<T>(j, val)) {};
    bool inRange(int i, int j) const
    {
        return i >= 0 && i < this->size() && j >= 0 && j < (*this)[0].size();
    };
};

template <typename T>
struct LinearSystemResult
{
    std::vector<T>    solution;
    std::vector<bool> uniquely_determined;
};

template <typename T>
LinearSystemResult<T> solve_linear_system(Matrix<T> coefficients, std::vector<T> constants)
{
    const std::size_t rows = coefficients.size();
    const std::size_t cols = coefficients[0].size();

    constexpr T epsilon = static_cast<T>(1e-10);

    std::vector<std::size_t> pivot_columns;
    std::size_t              pivot_row = 0;

    // Forward elimination and normalization.
    for (std::size_t col = 0; col < cols && pivot_row < rows; ++col)
    {
        // Find largest pivot.
        std::size_t largest_row = pivot_row;

        for (std::size_t r = pivot_row + 1; r < rows; ++r)
        {
            if (std::abs(coefficients[r][col]) > std::abs(coefficients[largest_row][col]))
            {
                largest_row = r;
            }
        }

        // No usable pivot: this is a free variable.
        if (std::abs(coefficients[largest_row][col]) < epsilon) continue;

        std::swap(coefficients[pivot_row], coefficients[largest_row]);
        std::swap(constants[pivot_row], constants[largest_row]);

        // Normalize pivot row.
        const T pivot = coefficients[pivot_row][col];

        for (std::size_t c = 0; c < cols; ++c)
            coefficients[pivot_row][c] /= pivot;

        constants[pivot_row] /= pivot;

        // Eliminate this column from every other row.
        for (std::size_t r = 0; r < rows; ++r)
        {
            if (r == pivot_row) continue;

            const T factor = coefficients[r][col];

            for (std::size_t c = 0; c < cols; ++c)
                coefficients[r][c] -= factor * coefficients[pivot_row][c];

            constants[r] -= factor * constants[pivot_row];
        }

        pivot_columns.push_back(col);
        ++pivot_row;
    }

    // Identify free variables.
    std::vector<bool> is_pivot(cols, false);

    for (const auto col : pivot_columns)
        is_pivot[col] = true;

    LinearSystemResult<T> result;
    result.solution.resize(cols, T{});
    result.uniquely_determined.resize(cols, false);

    // A free variable is not uniquely determined.
    for (std::size_t c = 0; c < cols; ++c)
    {
        if (!is_pivot[c]) continue;

        const auto row =
            std::find(pivot_columns.begin(), pivot_columns.end(), c) - pivot_columns.begin();

        bool unique = true;

        for (std::size_t free_col = 0; free_col < cols; ++free_col)
        {
            if (!is_pivot[free_col] && std::abs(coefficients[row][free_col]) > epsilon)
            {
                unique = false;
                break;
            }
        }

        if (unique)
        {
            result.solution[c]            = constants[row];
            result.uniquely_determined[c] = true;
        }
    }

    return result;
}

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
    Coord& operator+=(const Coord& rhs)
    {
        i += rhs.i;
        j += rhs.j;
        return *this;
    }

    std::string to_string() const { return std::to_string(i) + "," + std::to_string(j); }
};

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

inline Coord operator-(const Coord& lhs, const Coord& rhs)
{
    return {lhs.i - rhs.i, lhs.j - rhs.j};
}

inline Coord operator+(const Coord& lhs, const Coord& rhs)
{
    return {lhs.i + rhs.i, lhs.j + rhs.j};
}
inline Coord operator+(const Coord& lhs, const std::pair<int, int>& rhs)
{
    return {lhs.i + rhs.first, lhs.j + rhs.second};
}

inline bool operator==(const Coord& lhs, const Coord& rhs)
{
    return lhs.i == rhs.i && lhs.j == rhs.j;
}

inline Coord operator/(const Coord& lhs, const int& rhs)
{
    return {lhs.i / rhs, lhs.j / rhs};
}

inline Coord operator*(const Coord& lhs, const int& rhs)
{
    return {lhs.i * rhs, lhs.j * rhs};
}

inline Coord operator-(const Coord& coord)
{
    return {-coord.i, -coord.j};
}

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

template <>
inline char fromChar<char>(char c)
{
    return c;
}

template <typename T>
Matrix<T> readMatrix(std::istream& stream)
{
    Matrix<T> mat;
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

struct SignedNumber
{
    bool        negative;
    std::string magnitude;
};

inline SignedNumber parseNumber(const std::string& value)
{
    bool        negative  = !value.empty() && value.front() == '-';
    std::string magnitude = negative ? value.substr(1) : value;

    auto pos  = magnitude.find_first_not_of('0');
    magnitude = pos == std::string::npos ? "0" : magnitude.substr(pos);

    // Normalize negative zero.
    if (magnitude == "0") negative = false;

    return {negative, magnitude};
}
inline int compareMagnitude(const std::string& a, const std::string& b)
{
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;

    if (a == b) return 0;

    return a < b ? -1 : 1;
}
inline std::string addMagnitude(const std::string& s1, const std::string& s2)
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
inline std::string subtractMagnitude(const std::string& s1, const std::string& s2)
{
    std::string max = s1, min = s2;
    bool        negative = false;

    // Determine which number is larger
    if (s1.length() < s2.length() || (s1.length() == s2.length() && s1 < s2))
    {
        max      = s2;
        min      = s1;
        negative = true;
    }

    int         borrow = 0;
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

    if (pos == std::string::npos)
        result = "0";
    else
        result = result.substr(pos);

    if (negative && result != "0") result = "-" + result;

    return result;
}
inline std::string stringAdd(const std::string& s1, const std::string& s2)
{
    auto a = parseNumber(s1);
    auto b = parseNumber(s2);

    if (a.negative == b.negative)
    {
        auto result = addMagnitude(a.magnitude, b.magnitude);
        return a.negative && result != "0" ? "-" + result : result;
    }

    int cmp = compareMagnitude(a.magnitude, b.magnitude);

    if (cmp == 0) return "0";

    const auto& larger  = cmp > 0 ? a : b;
    const auto& smaller = cmp > 0 ? b : a;

    auto result = subtractMagnitude(larger.magnitude, smaller.magnitude);
    return larger.negative ? "-" + result : result;
}
inline std::string stringSubtract(const std::string& s1, const std::string& s2)
{
    auto b     = parseNumber(s2);
    b.negative = !b.negative;

    auto a = parseNumber(s1);

    if (a.negative == b.negative)
    {
        auto result = addMagnitude(a.magnitude, b.magnitude);
        return a.negative && result != "0" ? "-" + result : result;
    }

    int cmp = compareMagnitude(a.magnitude, b.magnitude);

    if (cmp == 0) return "0";

    const auto& larger  = cmp > 0 ? a : b;
    const auto& smaller = cmp > 0 ? b : a;

    auto result = subtractMagnitude(larger.magnitude, smaller.magnitude);
    return larger.negative ? "-" + result : result;
}

// Constants
const std::vector<std::pair<int, int>>
    DIR{{0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}, {-1, 0}, {-1, 1}};
const std::vector<std::pair<int, int>> DIAG_DIR{{1, 1}, {1, -1}, {-1, -1}, {-1, 1}};
const std::vector<std::pair<int, int>> VERT_DIR{{0, 1}, {0, -1}, {-1, 0}, {1, 0}};
constexpr std::pair<int, int>          WEST  = {0, -1};
constexpr std::pair<int, int>          NORTH = {-1, 0};
constexpr std::pair<int, int>          EAST  = {0, 1};
constexpr std::pair<int, int>          SOUTH = {1, 0};