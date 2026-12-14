#include <cstdio>
#include <fstream>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using ID_t = int;

struct Coordinate_t
{
    int X;
    int Y;
};

struct Delegate_t
{
    std::optional<Coordinate_t>(*Func)(ID_t, ID_t, Coordinate_t);
    ID_t Param1;
    ID_t Param2;
    Coordinate_t Param3;

    std::optional<Coordinate_t> operator() () const
    {
        return Func(Param1, Param2, Param3);
    }
};

std::unordered_map<ID_t, Coordinate_t> Cache;

std::unordered_map<ID_t, std::vector<Delegate_t>> DefinitionsList;

std::optional<Coordinate_t> GetCoordinates(ID_t Location)
{
    if (Cache.contains(Location))
    {
        return Cache[Location];
    }

    static std::unordered_set<ID_t> VisitStack;

    if (VisitStack.contains(Location))
    {
        return {};
    }

    VisitStack.insert(Location);

    std::optional<Coordinate_t> Result;

    for (const auto& Definition : DefinitionsList[Location])
    {
        Result = Definition();
        if (Result.has_value())
        {
            Cache.insert({Location, Result.value()});
            break;
        }
    }

    VisitStack.erase(Location);
    return Result;
}


std::optional<Coordinate_t> OffsetFunction(ID_t Source, ID_t, Coordinate_t Offset)
{
    if (const auto& SourceCoordinates = GetCoordinates(Source))
    {
        return Coordinate_t{
            SourceCoordinates->X + Offset.X,
            SourceCoordinates->Y + Offset.Y,
        };
    }

    return {};
}


std::optional<Coordinate_t> BetweenFunction(ID_t Left, ID_t Right, Coordinate_t)
{
    if (const auto& LeftCoordinates = GetCoordinates(Left))
    {
        if (const auto& RightCoordinates = GetCoordinates(Right))
        {
            return Coordinate_t{
                (LeftCoordinates->X + RightCoordinates->X) / 2,
                (LeftCoordinates->Y + RightCoordinates->Y) / 2,
            };
        }
    }

    return {};
}


std::optional<Coordinate_t> ExtrapolateFunction(ID_t Center, ID_t Right, Coordinate_t)
{
    if (const auto& CenterCoordinates = GetCoordinates(Center))
    {
        if (const auto& RightCoordinates = GetCoordinates(Right))
        {
            return Coordinate_t{
                CenterCoordinates->X * 2 - RightCoordinates->X,
                CenterCoordinates->Y * 2 - RightCoordinates->Y,
            };
        }
    }

    return {};
}


ID_t GetID(const std::string& Name)
{
    static ID_t UniqueID = 0;
    static std::unordered_map<std::string, ID_t> Names;

    auto It = Names.find(Name);
    if (It != Names.end())
    {
        return It->second;
    }

    Names.insert({Name, ++UniqueID});
    return UniqueID;
}


int main()
{
    std::ifstream Input("input.txt");

    std::unordered_map<ID_t, std::vector<std::pair<ID_t, ID_t>>> Betweens;
    std::unordered_map<ID_t, std::unordered_map<ID_t, Coordinate_t>> Offsets;

    ID_t ID1, ID2, ID3;
    Coordinate_t Coordinates;

    auto ExtractName = [&]
    {
        static std::string Buffer;
        Input >> Buffer;
        return GetID(Buffer);
    };

    while (Input.peek() != EOF)
    {
        ID1 = ExtractName();

        Input.ignore(4); // " is "

        switch (Input.peek())
        {
            case 'a':
            {
                Input.ignore(3); // "at "
                Input >> Coordinates.X;
                Input.ignore(1); // ","
                Input >> Coordinates.Y;

                Cache[ID1] = Coordinates;
                break;
            }
            case 'b':
            {
                Input.ignore(8); // "between "
                ID2 = ExtractName();
                Input.ignore(5); // " and "
                ID3 = ExtractName();

                Betweens[ID1].push_back({ID2, ID3});
                Betweens[ID1].push_back({ID3, ID2});
                break;
            }
            default:
            {
                Input >> Coordinates.X;
                Input.ignore(1); // ","
                Input >> Coordinates.Y;
                Input.ignore(6); // " from "
                ID2 = ExtractName();

                Offsets[ID1][ID2] = Coordinates;
                Offsets[ID2][ID1] = {-Coordinates.X, -Coordinates.Y};
                break;
            }
        }

        Input.ignore(1); // "\n"
    }

    auto ConnectTwo = [&](ID_t A, ID_t B, Coordinate_t Offset = {})
    {
        Offsets[A].insert({B, Offset});
        Offsets[B].insert({A, {-Offset.X, -Offset.Y}});
    };

    for (const auto& [Center1, Center1Sides] : Betweens)
    {
        for (const auto& [Left1, Right1] : Center1Sides)
        {
            for (const auto& [Center2, Center2Sides] : Betweens)
            {
                for (const auto& [Left2, Right2] : Center2Sides)
                {
                    if (Center1 == Center2)
                    {
                        if (Left1 == Left2 && Right1 != Right2)
                        {
                            ConnectTwo(Right1, Right2);
                        }

                        continue;
                    }

                    if (Left1 == Left2 && Right1 == Right2)
                    {
                        ConnectTwo(Center1, Center2);
                    }

                    if (Offsets[Left1].contains(Left2) && Offsets[Right1].contains(Right2))
                    {
                        ConnectTwo(Center1, Center2, Offsets[Left1][Left2]);
                    }
                }
            }
        }
    }

    for (const auto& [Destination, DestOffsets] : Offsets)
    {
        for (const auto& [Source, Offset] : DestOffsets)
        {
            DefinitionsList[Destination].push_back({OffsetFunction, Source, {}, Offset});
        }
    }

    for (const auto& [Center, Sides] : Betweens)
    {
        for (const auto& [Left, Right] : Sides)
        {
            DefinitionsList[Center].push_back({BetweenFunction, Left, Right});
            DefinitionsList[Left].push_back({ExtrapolateFunction, Center, Right});
        }
    }

    const auto& SHOVELCoordinates = GetCoordinates(GetID("SHOVEL"));
    const auto& XCoordinates = GetCoordinates(GetID("X"));

    printf("Part 1 answer: %d,%d\nPart 2 answer: %d,%d\n", SHOVELCoordinates->X, SHOVELCoordinates->Y, XCoordinates->X, XCoordinates->Y);
}
