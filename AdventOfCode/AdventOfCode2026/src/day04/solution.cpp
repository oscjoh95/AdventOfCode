#include "solution.hpp"

#include "common/common.hpp"

class PeriodGenerator
{
   public:
    const std::vector<char>& get_next()
    {
        if (period.empty())
        {
            period.push_back('r');
            return period;
        }
        auto idx = period.size() - 1;
        while (increment(period[idx]))
        {
            if (idx == 0)
            {
                period.push_back('r');
                break;
            }
            --idx;
        }
        return period;
    }

    std::size_t get_length() const { return period.size(); }

   private:
    std::vector<char> period = {};

    // Increments the character to the next one. Returns true on wraparound
    // red (r), orange (o), yellow (y), green (g), blue (b), violet (v).
    static bool increment(char& c)
    {
        switch (c)
        {
            case 'r':
                c = 'o';
                break;
            case 'o':
                c = 'y';
                break;
            case 'y':
                c = 'g';
                break;
            case 'g':
                c = 'b';
                break;
            case 'b':
                c = 'v';
                break;
            case 'v':
                c = 'r';
                return true;
        }
        return false;
    }
};

bool validate(const std::string& barcode, const std::vector<char>& period)
{
    std::size_t period_idx = 0;
    for (const auto& c : barcode)
    {
        if (c != '?' && c != period[period_idx % period.size()]) return false;
        ++period_idx;
    }
    return true;
}

std::size_t find_shortest_period_brute_force(const std::string& barcode)
{
    PeriodGenerator generator;

    while (!validate(barcode, generator.get_next()))
        ;

    return generator.get_length();
}

std::string solve_part1(std::istream& input)
{
    int res = 0;
    for (std::string line = read_line(input); !line.empty(); line = read_line(input))
    {
        res += find_shortest_period_brute_force(line);
    }
    return std::to_string(res);
}

bool validate(const std::string& barcode, std::size_t length)
{
    for (std::size_t start = 0; start < length; ++start)
    {
        char        c = '?';
        std::size_t m = 0;
        while (start + length * m < barcode.size())
        {
            const auto& curr = barcode[start + length * m];
            if (curr == '?')
            {
            }
            else if (c == '?')
            {
                c = curr;
            }
            else if (c != curr)
            {
                return false;
            }
            ++m;
        }
    }
    return true;
}

std::size_t find_shortest_period(const std::string& barcode)
{
    std::size_t length = 1;
    while (!validate(barcode, length))
    {
        ++length;
    }
    return length;
}

std::string solve_part2(std::istream& input)
{
    std::string barcode = "";
    for (std::string line = read_line(input); !line.empty(); line = read_line(input))
    {
        barcode += line;
    }

    return std::to_string(find_shortest_period(barcode));
}
