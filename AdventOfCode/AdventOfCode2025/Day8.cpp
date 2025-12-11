#include "Day8.h"

#include <string>

struct JunctionBox
{
    uint64_t                       id, x, y, z;
    std::vector<JunctionBox*> connections = std::vector<JunctionBox*>();

    double distanceTo(JunctionBox b)
    {
        uint64_t xx = x > b.x ? x-b.x : b.x - x;
        uint64_t yy = y > b.y ? y-b.y : b.y - y;
        uint64_t zz = z > b.z ? z-b.z : b.z - z;
        return sqrt(pow(xx, 2) + pow(yy, 2) + pow(zz, 2));
    }

    int walkCircuit(std::set<int>& visited)
    {
        if (visited.contains(id))
        {
            return 0;
        }
        visited.insert(id);
        int circSize = 1;
        for (auto& b : connections)
        {
            circSize += b->walkCircuit(visited);
        }
        return circSize;
    }
};

struct Dist
{
    double       distance;
    JunctionBox* b1;
    JunctionBox* b2;
    bool         operator<(const Dist& rhs) const { return distance < rhs.distance; }
    bool         operator>(const Dist& rhs) const { return distance > rhs.distance; }
};

void Day8::solve1()
{
    unsigned long long ans = 0;

    std::vector<JunctionBox> boxes;

    // Parse boxes
    int i = 0;
    while (readLine())
    {
        std::vector<int> coords;
        splitString(line, coords, ',');

        boxes.push_back(JunctionBox(i, coords[0], coords[1], coords[2]));
        i++;
    }

    // Calculate distances
    std::vector<Dist> dist;
    for (int i = 0; i < boxes.size() - 1; i++)
    {
        for (int j = i + 1; j < boxes.size(); j++)
        {
            dist.push_back(Dist(boxes[i].distanceTo(boxes[j]), &boxes[i], &boxes[j]));
        }
    }
    std::sort(dist.begin(), dist.end(), std::less<>());

    // connect 1000 shortest
    for (int i = 0; i < 1000; i++)
    {
        dist[i].b1->connections.push_back(dist[i].b2);
        dist[i].b2->connections.push_back(dist[i].b1);
    }

    std::set<int>    visited;
    std::vector<int> sizes;
    for (auto& b : boxes)
    {
        sizes.push_back(b.walkCircuit(visited));
    }
    std::sort(sizes.begin(), sizes.end(), std::greater<>());
    ans = sizes[0] * sizes[1] * sizes[2];

    mAns1 = std::to_string(ans);
}

void Day8::solve2()
{
    unsigned long long       ans = 0;
    std::vector<JunctionBox> boxes;
    // Parse boxes
    int i = 0;
    while (readLine())
    {
        std::vector<int> coords;
        splitString(line, coords, ',');

        boxes.push_back(JunctionBox(i, coords[0], coords[1], coords[2]));
        i++;
    }

    // Calculate distances
    std::vector<Dist> dist;
    for (int i = 0; i < boxes.size() - 1; i++)
    {
        for (int j = i + 1; j < boxes.size(); j++)
        {
            dist.push_back(Dist(boxes[i].distanceTo(boxes[j]), &boxes[i], &boxes[j]));
            if (dist.back().distance > 1000000000000)
                std::cout << "Overflow?" << std::endl;
        }
    }
    std::sort(dist.begin(), dist.end(), std::greater<>());


    // connect all
    for (int i = 0; i < dist.size(); i++)
    {
        dist[i].b1->connections.push_back(dist[i].b2);
        dist[i].b2->connections.push_back(dist[i].b1);
    }

    for (int i = 0; i < dist.size(); i++)
    {
        // disconnect
        dist[i].b1->connections.erase(std::find(dist[i].b1->connections.begin(), dist[i].b1->connections.end(), dist[i].b2));
        dist[i].b2->connections.erase(std::find(dist[i].b2->connections.begin(), dist[i].b2->connections.end(), dist[i].b1));
        if (dist[i].b1->connections.size() == 0 || dist[i].b2->connections.size() == 0)
        {
            ans = dist[i].b1->x * dist[i].b2->x;
            break;
        }
    }

    mAns2 = std::to_string(ans);
}