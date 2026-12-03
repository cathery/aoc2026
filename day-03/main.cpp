#include <cstdio>
#include <fstream>
#include <vector>

int main()
{
    std::size_t Part1Answer = 0;
    std::size_t Part2Answer = 0;

    std::vector<std::vector<bool>> Grid;

    std::ifstream Input("input.txt");

    while (Input.peek() != EOF)
    {
        auto& GridLine = Grid.emplace_back();

        while (true)
        {
            const char Character = Input.get();

            if (Character == '\n')
            {
                break;
            }

            GridLine.push_back(Character == '#');
        }
    }

    for (std::size_t YIndex = 0; YIndex != Grid.size() - 1; ++YIndex)
    {
        const auto& GridLine = Grid[YIndex];
        for (std::size_t XIndex = 0; XIndex != GridLine.size() - 1; ++XIndex)
        {
            if (!GridLine[XIndex])
            {
                continue;
            }

            const std::size_t MaxSide = std::min((Grid.size() - YIndex), (GridLine.size() - XIndex));

            for (std::size_t Side = 1; Side != MaxSide; ++Side)
            {
                const std::size_t MaxAngle = std::min((Grid.size() - YIndex - Side), XIndex + 1);

                for (std::size_t Angle = 0; Angle != MaxAngle; ++Angle)
                {
                    const bool bTopRight = Grid[YIndex+Angle][XIndex+Side];
                    const bool bBottomLeft = Grid[YIndex + Side][XIndex - Angle];
                    const bool bBottomRight = Grid[YIndex + Angle + Side][XIndex + Side - Angle];
                    const bool bSquare = bTopRight && bBottomLeft && bBottomRight;

                    Part1Answer += bSquare && Angle == 0;
                    Part2Answer += bSquare;
                }
            }
        }
    }

    printf("Part 1 answer: %lld\nPart 2 answer: %lld\n", Part1Answer, Part2Answer);
}
