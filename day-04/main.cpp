#include <cstdio>
#include <fstream>
#include <string>
#include <unordered_set>

std::size_t Solve(const std::string& Barcode, const std::unordered_set<char>& ValidCharacters)
{
    if (ValidCharacters.size() <= 1)
    {
        return 1;
    }

    for (std::size_t Index = 1; Index != Barcode.size(); ++Index)
    {
        bool bValidSolution = true;
        const size_t SolutionSize = Index+1;
        for (std::size_t SolIndex = 0; SolIndex != SolutionSize; ++SolIndex)
        {
            std::unordered_set<char> TargetCharacter{Barcode[SolIndex]};
            const auto& ReplacementCharacters = (Barcode[SolIndex] == '?') ? ValidCharacters : TargetCharacter;

            bool bHasValidReplacement = false;
            for (const char ReplacementCharacter : ReplacementCharacters)
            {
                bool bValidCharacter = true;
                for (std::size_t ReplacementIndex = SolIndex+SolutionSize; ReplacementIndex < Barcode.size(); ReplacementIndex += SolutionSize)
                {
                    const char BarcodeCharacter = Barcode[ReplacementIndex];
                    if (BarcodeCharacter != '?' && BarcodeCharacter != ReplacementCharacter)
                    {
                        bValidCharacter = false;
                        break;
                    }
                }

                if (bValidCharacter)
                {
                    bHasValidReplacement = true;
                    break;
                }
            }

            if (!bHasValidReplacement)
            {
                bValidSolution = false;
                break;
            }
        }

        if (bValidSolution)
        {
            return Index+1;
        }
    }

    return Barcode.size();
}


int main()
{
    std::size_t Part1Answer = 0;
    std::size_t Part2Answer = 0;

    std::string Barcode;
    std::string TotalBarcode;

    std::unordered_set<char> TotalCharacters;

    std::ifstream Input("input.txt");

    while(Input.peek() != EOF)
    {
        Input >> Barcode;
        Input.ignore(1);

        std::unordered_set<char> Characters;
        for (const char Character : Barcode)
        {
            if (Character != '?')
            {
                Characters.insert(Character);
            }
        }

        Part1Answer += Solve(Barcode, Characters);

        TotalBarcode.append(Barcode);
        TotalCharacters.insert(Characters.begin(), Characters.end());
    }

    Part2Answer = Solve(TotalBarcode, TotalCharacters);

    printf("Part 1 answer: %lld\nPart2 answer: %lld\n", Part1Answer, Part2Answer);
}
