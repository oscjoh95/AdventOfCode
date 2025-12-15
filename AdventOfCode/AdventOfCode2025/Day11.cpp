#include "Day11.h"

#include <map>
#include <queue>
#include <unordered_set>

struct Device
{
    std::string          name = "";
    std::vector<Device*> connections;
};

Device* getDevice(std::map<std::string, std::unique_ptr<Device>>& m, const std::string name)
{
    if (!m.contains(name))
    {
        m[name] = std::make_unique<Device>(name);
    }
    return m[name].get();
}

uint64_t
findPaths(std::map<std::string, std::unique_ptr<Device>>& m, std::string from, std::string to)
{
    uint64_t            count = 0;
    std::queue<Device*> q;
    q.push(getDevice(m, from));

    while (!q.empty())
    {
        auto curr = q.front();
        q.pop();

        if (curr->name == to)
        {
            count++;
            continue;
        }

        for (auto d : curr->connections)
        {
            q.push(d);
        }
    }
    return count;
}

void Day11::solve1()
{
    uint64_t ans = 0;

    // Read input
    std::map<std::string, std::unique_ptr<Device>> deviceMap;

    while (readLine())
    {
        Device*                  d = getDevice(deviceMap, line.substr(0, 3));
        std::vector<std::string> tmp;
        splitString(line, tmp);

        for (int i = 1; i < tmp.size(); i++)
        {
            d->connections.push_back(getDevice(deviceMap, tmp[i]));
        }
    }

    ans = findPaths(deviceMap, "you", "out");

    mAns1 = std::to_string(ans);
}

// Memoization stuff for part 2
struct State
{
    Device* device;
    uint8_t mask;  // bit 0: seen dac; bit 1: seen fft

    bool operator==(const State& other) const
    {
        return device->name == other.device->name && mask == other.mask;
    }
};
template <>
struct std::hash<State>
{
    size_t operator()(const State& s) const
    {
        return std::hash<Device*>()(s.device) ^ (s.mask << 1);
    }
};
std::unordered_map<State, uint64_t> memo;
// Doesn't seem to be any cycles so keeping track of visited nodes in path is probably not necessary.
// Will keep it anyway.
std::unordered_set<Device*> visiting;

// DFS
uint64_t findPaths(State node)
{
    if (visiting.contains(node.device)) return 0;
    if (node.device->name == "out") return ((node.mask & 1) && (node.mask & 2)) ? 1 : 0;
    if (memo.contains(node)) return memo[node];

    visiting.insert(node.device);

    uint64_t pathCount = 0;

    for (auto d : node.device->connections)
    {
        uint8_t newMask = node.mask;
        if (d->name == "dac") newMask |= 1;
        if (d->name == "fft") newMask |= 2;

        pathCount += findPaths({d, newMask});
    }

    visiting.erase(node.device);

    memo[node] = pathCount;
    return pathCount;
}

void Day11::solve2()
{
    uint64_t ans = 0;

    // Read input
    std::map<std::string, std::unique_ptr<Device>> deviceMap;

    while (readLine())
    {
        Device*                  d = getDevice(deviceMap, line.substr(0, 3));
        std::vector<std::string> tmp;
        splitString(line, tmp);

        for (int i = 1; i < tmp.size(); i++)
        {
            d->connections.push_back(getDevice(deviceMap, tmp[i]));
        }
    }

    ans = findPaths({getDevice(deviceMap, "svr"), 0});

    mAns2 = std::to_string(ans);
}