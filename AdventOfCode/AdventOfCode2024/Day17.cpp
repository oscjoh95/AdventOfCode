#include "Day17.h"

void Day17::solve1()
{
    readLine();
    std::vector<std::string> v;
    splitString(line, v, ' ');
    A = atoi(v.back().c_str());
    readLine();
    splitString(line, v, ' ');
    B = atoi(v.back().c_str());
    readLine();
    splitString(line, v, ' ');
    C = atoi(v.back().c_str());
    readLine();
    readLine();
    splitString(line, v, ' ');
    splitString(v.back(), program, ',');

    execute();
    mAns1 = std::string(output.begin(), output.end() - 1);
}

/*
2,4: B = A%8
1,5: B = B ^ 5
7,5: C = A/(1 << B)
0,3: A = A/(1<<3)
1,6: B = B ^ 6
4,3: B = B ^ C
5,5: out = B%8
3,0: Until A == 0
*/

void Day17::solve2()
{
    program.clear();
    readLine();
    std::vector<std::string> v;
    splitString(line, v, ' ');
    A = atoi(v.back().c_str());
    readLine();
    splitString(line, v, ' ');
    B = atoi(v.back().c_str());
    readLine();
    splitString(line, v, ' ');
    C = atoi(v.back().c_str());
    readLine();
    readLine();
    splitString(line, v, ' ');
    splitString(v.back(), program, ',');
   
    std::string programString;
    for (auto x : program)
        programString += std::to_string(x) + ",";
    unsigned long long ans     = 0;
    while (output != programString)
    {
        ans = (ans << 3) - 1;
        do
        {
            ans += 1;
            A      = ans;
            B      = 0;
            C      = 0;
            pc     = 0;
            output = "";
            execute();
        } while ((output != std::string(programString.end() - output.size(), programString.end())));
        std::cout << ans << " " << output << std::endl;
    }

    mAns2 = std::to_string(ans);
}

void Day17::execute()
{
    while (pc < program.size())
    {
        bool skipInc = false;
        int  op      = program.at(pc + 1);
        switch (program.at(pc))
        {
            case 0:
                A = static_cast<unsigned long long>(A / (1 << getOperand(op)));
                break;
            case 1:
                B ^= op;
                break;
            case 2:
                B = getOperand(op) % 8;
                break;
            case 3:
                if (A == 0)
                    break;
                else
                    pc = op;
                continue;
                break;
            case 4:
                B = B ^ C;
                break;
            case 5:
                output += std::to_string(getOperand(op) % 8) + ",";
                break;
            case 6:
                B = static_cast<unsigned long long>(A / (1 << getOperand(op)));
                break;
            case 7:
                C = static_cast<unsigned long long>(A / (1 << getOperand(op)));
                break;
        }
        pc += 2;
    }
}

unsigned long long Day17::getOperand(int op)
{
    if (op <= 3) return op;
    if (op == 4) return A;
    if (op == 5) return B;
    if (op == 6)
        return C;
    else
        std::cout << "ERROR" << std::endl;
}