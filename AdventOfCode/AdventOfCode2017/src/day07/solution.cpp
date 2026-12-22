#include "solution.hpp"

#include <ranges>

#include "common/common.hpp"

struct TowerNode
{
    std::vector<std::string> children;
    std::string              name;
    int                      weight;
};

std::unordered_map<std::string, TowerNode> parse_tower(std::istream& input)
{
    std::unordered_map<std::string, TowerNode> nodes;
    for (auto vec = read_horizontal_vector<std::string>(input); !vec.empty();
         vec      = read_horizontal_vector<std::string>(input))
    {
        TowerNode node;
        node.name   = vec[0];
        node.weight = std::stoi(vec[1].substr(1, vec[1].size() - 2));
        for (int i = 3; i < vec.size(); ++i)
        {
            if (vec[i].ends_with(',')) vec[i].pop_back();
            node.children.push_back(vec[i]);
        }
        nodes.emplace(node.name, std::move(node));
    }
    return nodes;
}

std::string find_root(const std::unordered_map<std::string, TowerNode>& towers)
{
    std::set<std::string> towers_referenced;
    for (const auto& tower : std::ranges::views::values(towers))
    {
        for (const auto& child : tower.children)
            towers_referenced.insert(child);
    }

    for (const auto& id : std::ranges::views::keys(towers))
    {
        if (!towers_referenced.contains(id)) return id;
    }
    return "";
}

std::string solve_part1(std::istream& input)
{
    const auto towers = parse_tower(input);
    return find_root(towers);
}

std::size_t find_bad_weight(
    const std::unordered_map<std::string, TowerNode>& towers,
    const std::string&                                curr,
    std::string&                                      bad_node,
    std::unordered_map<std::string, std::size_t>&     weights)
{
    std::unordered_map<std::size_t, std::size_t> weight_counts;
    for (const auto& child : towers.at(curr).children)
    {
        weight_counts[find_bad_weight(towers, child, bad_node, weights)]++;
    }

    if (weight_counts.size() > 1 && bad_node.empty())
        bad_node = curr;

    // Sum weights
    std::size_t sum = 0;
    for (const auto& [weight, count] : weight_counts)
        sum += weight * count;

    weights[curr] = sum + towers.at(curr).weight; return weights.at(curr);
}

std::string solve_part2(std::istream& input)
{
    const auto towers = parse_tower(input);
    const auto root   = find_root(towers);

    std::string                                  bad_node;
    std::unordered_map<std::string, std::size_t> weights;
    find_bad_weight(towers, root, bad_node, weights);
    std::unordered_map<std::size_t, std::size_t> weight_counts;
    for (const auto& child : towers.at(bad_node).children)
    {
        weight_counts[weights.at(child)]++;
    }

    std::string actual_bad_node;
    std::string one_good_node;
    for (const auto& child : towers.at(bad_node).children)
    {
        if (weight_counts[weights.at(child)] == 1)
            actual_bad_node = child;
        else
            one_good_node = child;
    }

    int diff = static_cast<int>(weights[one_good_node]) - static_cast<int>(weights[actual_bad_node]);
    return std::to_string(towers.at(actual_bad_node).weight + diff);
}
