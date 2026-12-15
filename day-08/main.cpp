#include <cmath>
#include <cstdio>
#include <fstream>
#include <string>

std::string GetPassPasswordWord(const std::string& Seed, std::size_t Start, std::size_t Length)
{
    std::string Result;
    Result.reserve(Length);

    for (std::size_t Index = 0; Index != Length; ++Index)
    {
        std::size_t CharacterIndex = Start + Index - 1;

        while (CharacterIndex >= Seed.size())
        {
            const std::size_t CharacterCount = CharacterIndex - Seed.size() + 1;

            const std::size_t Step = std::ceil((std::sqrt((CharacterCount * 8) + 1) - 1) / 2);

            const std::size_t StepStartIndex = Seed.size() + ((Step * (Step-1)) / 2);

            const std::size_t IndexInStep = CharacterIndex - StepStartIndex;

            CharacterIndex = (Step - IndexInStep - 1) + (Step-1);
        }

        Result += Seed[CharacterIndex];
    }

    return Result;
}

int main()
{
    std::ifstream Input("input.txt");

    std::string Seed;
    std::size_t PasswordStart, PasswordLength{};

    if (Input)
    {
        Input.ignore(6); // "Seed: "
        Input >> Seed;
        Input.ignore(17); // "\nPassword start: "
        Input >> PasswordStart;
        Input.ignore(18); // "\nPassword length: "
        Input >> PasswordLength;
    }

    const auto& Part1Answer = GetPassPasswordWord(Seed, PasswordStart, PasswordLength);
    const auto& Part2Answer = GetPassPasswordWord(Seed, PasswordStart + 100000000000000, PasswordLength);

    printf("Part 1 answer: %s\nPart 2 answer: %s\n", Part1Answer.data(), Part2Answer.data());
}
