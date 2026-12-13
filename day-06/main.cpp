#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <unordered_map>
#include <unordered_set>

using ID_t = int;

struct Coordinate_t
{
    int X;
    int Y;
};

int main()
{
    std::unordered_map<ID_t, std::unordered_set<ID_t>> Connections;

    std::ifstream Input("input.txt");

    while (Input.peek() != EOF)
    {
        ID_t Source, Destination;
        Input >> Source;

        do
        {
            Input.ignore(1);
            Input >> Destination;
            Connections[Source].insert(Destination);
            Connections[Destination].insert(Source);
        }
        while (Input.peek() == ',');

        Input.ignore(1);
    }

    Coordinate_t PositionID1{};
    Coordinate_t PositionID2{};
    Coordinate_t PositionID2026{};

    ID_t CurrentID = 0;
    ID_t NextID = 0;
    ID_t AvoidNeighborID = 0;
    ID_t CenterID = 0;

    int GridSize = 0;

    Coordinate_t Position{0,0};
    Coordinate_t Direction{1,0};

    for (const auto& [ID, Neighbors] : Connections)
    {
        if (Neighbors.size() == 2)
        {
            CurrentID = ID;
            break;
        }
    }

    while (CurrentID > 0)
    {
        switch (CurrentID)
        {
            case 1:
                PositionID1 = Position;
                break;
            case 2:
                PositionID2 = Position;
                break;
            case 2026:
                PositionID2026 = Position;
                break;
        }

        if (Position.X == Position.Y && Position.X == GridSize / 2)
        {
            CenterID = CurrentID;
        }

        for (const ID_t NeighborID : Connections[CurrentID])
        {
            auto& NeighborConns = Connections[NeighborID];

            if (NextID == 0 && NeighborID != AvoidNeighborID && NeighborConns.size() < 4)
            {
                NextID = NeighborID;

                Position.X += Direction.X;
                Position.Y += Direction.Y;

                if (NeighborConns.size() == 2)
                {
                    AvoidNeighborID = 0;
                    for (const ID_t ConnectionID : Connections[CurrentID])
                    {
                        if (ConnectionID != NeighborID)
                        {
                            AvoidNeighborID = ConnectionID;
                        }
                    }

                    GridSize = std::max(GridSize, Position.X);
                    Direction = {Direction.Y * -1, Direction.X};
                }
            }

            NeighborConns.erase(CurrentID);
        }

        Connections.erase(CurrentID);
        CurrentID = NextID;
        NextID = 0;
    }

    constexpr Coordinate_t TrueID1{47,30};
    constexpr Coordinate_t TrueID2{29,59};

    if (std::abs(PositionID1.X - PositionID2.X) != std::abs(TrueID1.X - TrueID2.X))
    {
        std::swap(PositionID1.X, PositionID1.Y);
        std::swap(PositionID2.X, PositionID2.Y);
        std::swap(PositionID2026.X, PositionID2026.Y);
    }

    if (PositionID1.X > PositionID2.X != TrueID1.X > TrueID2.X)
    {
        PositionID1.X = GridSize - PositionID1.X;
        PositionID2026.X = GridSize - PositionID2026.X;
    }

    if (PositionID1.Y > PositionID2.Y != TrueID1.Y > TrueID2.Y)
    {
        PositionID1.Y = GridSize - PositionID1.Y;
        PositionID2026.Y = GridSize - PositionID2026.Y;
    }

    const Coordinate_t Offset{TrueID1.X - PositionID1.X, TrueID1.Y - PositionID1.Y};
    const Coordinate_t TrueID2026{PositionID2026.X + Offset.X, PositionID2026.Y + Offset.Y};

    printf("Part 1 answer: %d\nPart 2 answer: %d,%d\n", CenterID, TrueID2026.X, TrueID2026.Y);
}
