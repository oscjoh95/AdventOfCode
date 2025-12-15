#include "Day12.h"

struct Package
{
    Matrix<std::string> shape;
    uint8_t             size;

    void calculateSize()
    {
        size = 0;
        for (const auto& row : shape)
        {
            for (const auto& el : row)
            {
                if (el == "#") size++;
            }
        }
    }
};

struct Tree
{
    uint8_t              x, y;
    std::vector<uint8_t> packages;
};

uint64_t removeTrivialInvalidTrees(std::vector<Tree>& trees, std::vector<Package>& packages)
{
    // Total size of packages are larger than tree area
    uint64_t initialSize = trees.size();
    std::erase_if(trees, [&](const Tree& tree) {
        uint64_t packageArea = 0;
        for (int j = 0; j < tree.packages.size(); j++)
        {
            packageArea += packages[j].size * tree.packages[j];
        }
        return tree.x * tree.y < packageArea;
    });
    return initialSize - trees.size();
}

uint64_t removeTrivialValidTrees(std::vector<Tree>& trees)
{
    // Assume all packages have shape 3x3. Will they fit?
    uint64_t initialSize = trees.size();
    std::erase_if(trees, [&](const Tree& tree) {
        uint64_t nPackages = 0;
        for (auto p : tree.packages)
            nPackages += p;
        return (tree.x / 3) * (tree.y / 3) >= nPackages;
    });

    return initialSize - trees.size();
}

void Day12::solve1()
{
    uint64_t             ans = 0;
    std::vector<Package> packages;
    std::vector<Tree>    trees;

    // Read package input
    while (readLine())
    {
        if (std::find(line.begin(), line.end(), 'x') != line.end()) break;
        if (line.empty()) continue;

        Package p;

        readMatrix(p.shape);
        p.calculateSize();

        packages.push_back(p);
    }
    // Read tree input
    do
    {
        Tree                 t;
        std::vector<uint8_t> tmp;
        // x,y
        splitString(line.substr(0, line.find(':')), tmp, 'x');
        t.x = tmp[0];
        t.y = tmp[1];

        tmp.clear();
        // packages
        splitString(line.substr(line.find(':') + 2), tmp);
        t.packages = tmp;
        trees.push_back(t);
    } while (readLine());

    uint64_t totalTrees          = trees.size();
    uint64_t trivialInvalidTrees = removeTrivialInvalidTrees(trees, packages);
    uint64_t trivialValidTrees   = removeTrivialValidTrees(trees);
    // No trees left after going through trivial trees
    ans = trivialValidTrees;
    mAns1 = std::to_string(ans);
}

void Day12::solve2()
{
    uint64_t ans = 0;

    mAns2 = std::to_string(ans);
}
