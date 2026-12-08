#include <cstdio>
#include <fstream>
#include <queue>
#include <unordered_set>
#include <vector>

int Mask(int Input)
{
    int Result = 10;

    while (Input >= 10)
    {
        Result *= 10;
        Input /= 10;
    }

    return Result;
}

int AppendFunction(int Input, int Appendage, int)
{
    return Input * Mask(Appendage) + Appendage;
}

int MultiplyFunction(int Input, int Multiplier, int)
{
    return Input * Multiplier;
}

int DivideFunction(int Input, int Divisor, int)
{
    return Input / Divisor;
}

int ReplaceFunction(int Input, int Pattern, int Replacement)
{
    const int PatternMask = Mask(Pattern);
    const int ReplacementMask = Mask(Replacement);

    int Result = 0;
    int ResultMask = 1;

    do
    {
        if ((Input % PatternMask) == Pattern)
        {
            Result += Replacement * ResultMask;
            ResultMask *= ReplacementMask;
            Input /= PatternMask;
        }
        else
        {
            Result += (Input % 10) * ResultMask;
            ResultMask *= 10;
            Input /= 10;
        }
    }
    while (Input > 0);

    return Result;
}

int OctalFunction(int Input, int, int)
{
    int Result = 0;
    int DecimalPlacement = 1;

    while (Input > 0)
    {
        Result += (Input % 8) * DecimalPlacement;
        Input /= 8;
        DecimalPlacement *= 10;
    }

    return Result;
}

int BackspaceFunction(int Input, int, int)
{
    return Input / 10;
}

struct Button
{
    int(*Func)(int, int, int);
    int Param1;
    int Param2;

    int operator() (int Input) const
    {
        return Func(Input, Param1, Param2);
    }
};

int main()
{
    int Part1Answer = 0;
    int Part2Answer = 0;

    std::ifstream Input("input.txt");

    std::vector<Button> Buttons;

    int Number1, Number2;
    while (Input.peek() != EOF)
    {
        Input.ignore(1); // "["
        switch (Input.peek())
        {
            case 'b':
                Buttons.push_back({BackspaceFunction});
                Input.ignore(4); // "bksp"
                break;
            case 'o':
                Buttons.push_back({OctalFunction});
                Input.ignore(3); // "oct"
                break;
            case '*':
                Input.ignore(1); // "*"
                Input >> Number1 ;
                Buttons.push_back({MultiplyFunction, Number1});
                break;
            case '/':
                Input.ignore(1); // "/"
                Input >> Number1;
                Buttons.push_back({DivideFunction, Number1});
                break;
            default:
                Input >> Number1;
                if (Input.peek() == '-')
                {
                    Input.ignore(2); // "->"
                    Input >> Number2;
                    Buttons.push_back({ReplaceFunction, Number1, Number2});
                }
                else
                {
                    Buttons.push_back({AppendFunction, Number1});
                }
        }
        Input.ignore(2); // "] "
    }

    std::unordered_set<int> Part1PossibleNumbers;

    for (const auto& Button1 : Buttons)
    {
        Part1PossibleNumbers.insert(Button1(0));
        for (const auto& Button2 : Buttons)
        {
            Part1PossibleNumbers.insert(Button2(Button1(0)));
            for (const auto& Button3 : Buttons)
            {
                Part1PossibleNumbers.insert(Button3(Button2(Button1(0))));
            }
        }
    }

    std::unordered_set<int> Part2PossibleNumbers;
    std::queue<int> NumbersToVisit;
    NumbersToVisit.push(0);

    while (!NumbersToVisit.empty())
    {
        const int Number = NumbersToVisit.front();
        NumbersToVisit.pop();

        for (const auto& Button : Buttons)
        {
            const int Result = Button(Number);

            if (Result <= 9999 && !Part2PossibleNumbers.contains(Result))
            {
                Part2PossibleNumbers.insert(Result);
                NumbersToVisit.push(Result);
            }
        }
    }

    for (const auto& Number : Part1PossibleNumbers)
    {
        Part1Answer += Number;
    }

    for (const auto& Number : Part2PossibleNumbers)
    {
        Part2Answer += Number;
    }

    printf("Part 1 answer: %d\nPart 2 answer: %d\n", Part1Answer, Part2Answer);
}