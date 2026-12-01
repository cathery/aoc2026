#include <cstdint>
#include <cstdio>
#include <fstream>
#include <map>
#include <set>
#include <ranges>

int main()
{
    std::ifstream Input("input.txt");

    using ID_t = int32_t;
    using Frequency_t = int32_t;

    std::map<ID_t, Frequency_t> IDFrequencies;
    std::map<Frequency_t, std::set<ID_t>> SortedFrequencies;

    int32_t Part1Solution = 1;
    int32_t Part2Solution = 1;

    while (Input.peek() != EOF)
    {
        ID_t ID;
        Input >> ID;
        Input.ignore(1);

        auto& Frequency = IDFrequencies[ID];

        SortedFrequencies[Frequency].erase(ID);

        ++Frequency;

        SortedFrequencies[Frequency].insert(ID);
    }

    [&]
    {
        int32_t Count = 0;
        for (const auto& [Frequency, IDs] : SortedFrequencies | std::views::reverse)
        {
            for (const auto& ID : IDs)
            {
                Part1Solution *= ID;

                if (++Count == 3)
                {
                    return;
                }
            }
        }
    }();

    [&]
    {
        int32_t Count = 0;
        for (const auto& [Frequency, IDs] : SortedFrequencies)
        {
            for (const auto& ID : IDs)
            {
                Part2Solution *= ID;

                if (++Count == 3)
                {
                    return;
                }
            }
        }
    }();

    printf("Part 1: %d\nPart 2: %d\n", Part1Solution, Part2Solution);
}