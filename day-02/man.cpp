typedef decltype(0) Num_t;
typedef decltype([]{}()) Hollow_t;
typedef struct { Hollow_t* Buffer; } Data_t;

extern "C" {
    Data_t* fopen(const char *, const char *);
    Num_t fclose(Data_t*);
    Num_t fgetc(Data_t*);

    Num_t puts(const char*);
    Num_t putchar(Num_t);

    double log10(double);
    double pow(double, double);
}

Num_t GetRange(Num_t CurrentColor, Num_t TargetColor)
{
    return ((6 + TargetColor - CurrentColor) % 6) + (6 * (CurrentColor == TargetColor));
}

Hollow_t OutputNumber(Num_t Number)
{
    const Num_t NumberLength = (Num_t(log10(Number)) * (Number > 0)) + 1;
    for (Num_t Count = NumberLength; Count > 0; --Count)
    {
        putchar(((Number / Num_t(pow(10, Count - 1))) % 10) + '0');
    }
}

asm("\x6D\x61\x69\x6E: .global \x6D\x61\x69\x6E\n"
    "jmp start");

extern "C" Num_t start()
{
    Num_t Part1Range = 0;
    Num_t Part2Range = 0;

    Num_t ProgramCounts[6]{};

    Num_t ColorMap[0x100];
    ColorMap['r'] = 0;
    ColorMap['o'] = 1;
    ColorMap['y'] = 2;
    ColorMap['g'] = 3;
    ColorMap['b'] = 4;
    ColorMap['v'] = 5;

    auto* Data = fopen("\x69\x6e\x70\x75\x74.txt", "r");

    for(;Data;)
    {
        for(char Character; (Character = fgetc(Data)) > 32;)
        {
            const Num_t CurrentColor = Part1Range % 6;
            const Num_t TargetColor = ColorMap[Character];

            Part1Range += GetRange(CurrentColor, TargetColor);

            ++ProgramCounts[TargetColor];
        }

        fclose(Data);
        break;
    }

    for (Num_t Program = 0; Program != 6; ++Program)
    {
        const Num_t TargetColor = 6 - Program - (6 * (Program == 0));
        const Num_t CurrentColor = Part2Range % 6;

        const Num_t Count = ProgramCounts[TargetColor];

        const Num_t TotalRangeForProgram = GetRange(CurrentColor,TargetColor) + (6 * (Count - 1));

        Part2Range += TotalRangeForProgram * (Count > 0);
    }

    puts("Part 1 answer: ");
    OutputNumber(Part1Range);
    puts("\nPart 2 answer: ");
    OutputNumber(Part2Range);
    puts("");

    return 0;
}