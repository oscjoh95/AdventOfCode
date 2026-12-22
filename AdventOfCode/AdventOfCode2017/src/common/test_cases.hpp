
#pragma once

#include <cctype>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include <gtest/gtest.h>

namespace aoc
{
    struct TestCase
    {
        std::string name;
        std::string input;
        std::string expected;
    };

    inline std::vector<TestCase> load_test_cases(
        const std::filesystem::path& path)
    {
        std::ifstream file(path);

        if (!file)
            throw std::runtime_error(
                "Failed to open test cases: " + path.string());

        std::vector<TestCase> cases;
        TestCase current;
        bool has_body = false;

        auto finish_case = [&]
        {
            if (current.name.empty() || current.expected.empty())
                throw std::runtime_error(
                    "Test case requires both name and expected value in " +
                    path.string());

            cases.push_back(std::move(current));
            current = TestCase{};
            has_body = false;
        };

        std::string line;

        while (std::getline(file, line))
        {
            // Remove Windows carriage return.
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            if (line == "---")
            {
                finish_case();
                continue;
            }

            // Metadata is only recognized before the input body.
            if (!has_body && line.starts_with("# name: "))
            {
                current.name = line.substr(8);
                continue;
            }

            if (!has_body && line.starts_with("# expected: "))
            {
                current.expected = line.substr(12);
                continue;
            }

            has_body = true;
            current.input += line + '\n';
        }

        if (!current.name.empty() || !current.expected.empty() || has_body)
            finish_case();

        if (cases.empty())
            return {};

        return cases;
    }

    inline std::string test_name(
        const testing::TestParamInfo<TestCase>& info)
    {
        std::string result = "Case" + std::to_string(info.index) + "_";

        for (const unsigned char c : info.param.name)
        {
            if (std::isalnum(c))
                result += static_cast<char>(c);
            else
                result += '_';
        }

        return result;
    }
}
