#include "Day9.h"

void Day9::solve1()
{
    readLine();

    int id = 0;
    int i  = 0;
    while (i < line.size())
    {
        for (int j = 0; j < atoi(line.substr(i, 1).c_str()); j++)
        {
            drive.push_back(id);
        }
        i++;
        if (i == line.size()) break;
        for (int j = 0; j < atoi(line.substr(i, 1).c_str()); j++)
        {
            drive.push_back(-1);
        }
        i++;
        id++;
    }
    i     = 0;
    int j = drive.size() - 1;

    while (i != j)
    {
        if (drive.at(i) == -1)
        {
            while (drive.at(j) == -1 && i != j)
            {
                j--;
            }
            if (i != j)
            {
                drive.at(i) = drive.at(j);
                drive.at(j) = -1;
            }
        }
        else
        {
            i++;
        }
    }

    unsigned long long checksum = 0;
    i                           = 0;
    while (drive.at(i) != -1)
    {
        if (checksum + i * drive.at(i) < checksum) throw;  // Guard for overflow
        checksum += i * drive.at(i);
        i++;
    }
    mAns1 = std::to_string(checksum);
}

void Day9::solve2()
{
    drive.clear();
    int id = 0;
    int i  = 0;
    while (i < line.size())
    {
        for (int j = 0; j < atoi(line.substr(i, 1).c_str()); j++)
        {
            drive.push_back(id);
        }
        i++;
        if (i == line.size()) break;
        for (int j = 0; j < atoi(line.substr(i, 1).c_str()); j++)
        {
            drive.push_back(-1);
        }
        i++;
        id++;
    }
    int j = drive.size() - 1;

    while (true)
    {
        int blockSize = findNextBlock(j);
        if (blockSize == -1) break;
        i                 = 0;
        int freeBlockSize = findNextFreeBlock(i);
        while (freeBlockSize < blockSize && i < j)
        {
            freeBlockSize = findNextFreeBlock(i);
        }
        if (i > j) continue;  // No free block large enough

        // move block
        std::fill(drive.begin() + i, drive.begin() + i + blockSize, drive.at(j));
        std::fill(drive.begin() + j, drive.begin() + j + blockSize, -1);
    }

    // Checksum
    unsigned long long checksum = 0;
    i                           = 0;
    while (i < drive.size())
    {
        if (drive.at(i) != -1)
        {
            if (checksum + i * drive.at(i) < checksum) throw;  // Guard for overflow
            checksum += i * drive.at(i);
        }
        i++;
    }
    mAns2 = std::to_string(checksum);
}

int Day9::findNextFreeBlock(int& i)
{
    while (i < drive.size() && drive.at(i) == -1)
    {
        i++;
    }
    if (i == drive.size()) return -1;
    while (i < drive.size() && drive.at(i) != -1)
    {
        i++;
    }
    if (i == drive.size()) return -1;
    int x = 0;
    while (i + x < drive.size() && drive.at(i + x) == -1)
    {
        x++;
    }
    return x;
}

int Day9::findNextBlock(int& j)
{
    while (j >= 0 && (drive.at(j) == -1 || movedIds.count(drive.at(j)) > 0))
    {
        j--;
    }
    if (j == -1) return -1;
    int x = 0;
    while (j - x >= 0 && drive.at(j - x) == drive.at(j))
    {
        x++;
    }
    j = j - x + 1;
    movedIds.insert(drive.at(j));
    return x;
}