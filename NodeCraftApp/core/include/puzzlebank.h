#pragma once
#include "PuzzleTypes.h"


class PuzzleBank
{
public:
    // Returns number of puzzles per difficulty (currently 5)
    static int count(Difficulty difficulty);

    // Returns puzzle by difficulty and index (0-based)
    static PuzzleDef get(Difficulty difficulty, int index);

    // Returns all puzzles for a given difficulty
    static int randomIndex(Difficulty difficulty);
    static PuzzleDef getRandom(Difficulty difficulty);
};


