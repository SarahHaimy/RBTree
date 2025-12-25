#include "puzzlebank.h"
#include <iostream>
//#include <QRandomGenerator>
using namespace std;

static const int E1_KEYS[] = {10, 5, 20, 3, 7, 15, 25};
static const int E2_KEYS[] = {30, 15, 40, 10, 20, 35, 50};
static const int E3_KEYS[] = {8, 4, 12, 2, 6, 10, 14};
static const int E4_KEYS[] = {16, 8, 24, 4, 12, 20, 28};
static const int E5_KEYS[] = {50, 25, 75, 10, 30, 60, 80};

// -----------------------------
// MEDIUM puzzle key arrays
// -----------------------------
static const int M1_KEYS[] = {50, 25, 75, 10, 30, 60, 80, 5, 15, 27, 55};
static const int M2_KEYS[] = {20, 10, 30, 5, 15, 25, 35, 1, 8, 12, 18};
static const int M3_KEYS[] = {40, 20, 60, 10, 30, 50, 70, 5, 15, 27, 33};
static const int M4_KEYS[] = {90, 45, 120, 30, 60, 105, 135, 15, 40, 55, 75};
static const int M5_KEYS[] = {35, 18, 52, 9, 27, 44, 63, 4, 12, 22, 31};

// -----------------------------
// HARD puzzle key arrays
// -----------------------------
static const int H1_KEYS[] = {40, 20, 60, 10, 30, 50, 70, 5, 15, 25, 35, 45, 55, 65, 75};
static const int H2_KEYS[] = {100, 50, 150, 25, 75, 125, 175, 10, 35, 60, 90, 110, 140, 160, 190};
static const int H3_KEYS[] = {70, 35, 105, 20, 50, 90, 120, 10, 30, 40, 60, 80, 95, 115, 130};
static const int H4_KEYS[] = {55, 28, 82, 14, 42, 68, 96, 7, 21, 35, 49, 62, 75, 89, 110};
static const int H5_KEYS[] = {60, 30, 90, 15, 45, 75, 105, 8, 22, 37, 52, 67, 83, 98, 115};

static const Corruption E1_CORR[] = { {CorruptionType::RootRed, 0} };
static const Corruption E2_CORR[] = { {CorruptionType::RootRed, 0} };
static const Corruption E3_CORR[] = { {CorruptionType::RootRed, 0} };
static const Corruption E4_CORR[] = { {CorruptionType::RootRed, 0} };
static const Corruption E5_CORR[] = { {CorruptionType::RootRed, 0} };

// MEDIUM: 1–2 corruptions (introduce RedRedWithParent / BlackHeight)
static const Corruption M1_CORR[] = {
    {CorruptionType::RedRedWithParent, 15} // pick a non-root key
};
static const Corruption M2_CORR[] = {
    {CorruptionType::RedRedWithParent, 12}
};
static const Corruption M3_CORR[] = {
    {CorruptionType::RedRedWithParent, 27},
    {CorruptionType::BlackHeight,      10}
};
static const Corruption M4_CORR[] = {
    {CorruptionType::BlackHeight, 40}
};
static const Corruption M5_CORR[] = {
    {CorruptionType::RedRedWithParent, 22}
};

// HARD: 2 corruptions (more challenging)
static const Corruption H1_CORR[] = {
    {CorruptionType::BlackHeight,      25},
    {CorruptionType::RedRedWithParent, 15}
};
static const Corruption H2_CORR[] = {
    {CorruptionType::BlackHeight,      60},
    {CorruptionType::RedRedWithParent, 35}
};
static const Corruption H3_CORR[] = {
    {CorruptionType::BlackHeight,      80},
    {CorruptionType::RedRedWithParent, 30}
};
static const Corruption H4_CORR[] = {
    {CorruptionType::BlackHeight,      62},
    {CorruptionType::RedRedWithParent, 21}
};
static const Corruption H5_CORR[] = {
    {CorruptionType::BlackHeight,      67},
    {CorruptionType::RedRedWithParent, 37}
};

// =========================================================
// 3) PUZZLE ARRAYS (5 per difficulty)
// =========================================================

static const PuzzleDef EASY_PUZZLES[] = {
    {"E1", Difficulty::Easy, E1_KEYS, 7,  E1_CORR, 1},
    {"E2", Difficulty::Easy, E2_KEYS, 7,  E2_CORR, 1},
    {"E3", Difficulty::Easy, E3_KEYS, 7,  E3_CORR, 1},
    {"E4", Difficulty::Easy, E4_KEYS, 7,  E4_CORR, 1},
    {"E5", Difficulty::Easy, E5_KEYS, 7,  E5_CORR, 1}
};

static const PuzzleDef MEDIUM_PUZZLES[] = {
    {"M1", Difficulty::Medium, M1_KEYS, 11, M1_CORR, 1},
    {"M2", Difficulty::Medium, M2_KEYS, 11, M2_CORR, 1},
    {"M3", Difficulty::Medium, M3_KEYS, 11, M3_CORR, 2},
    {"M4", Difficulty::Medium, M4_KEYS, 11, M4_CORR, 1},
    {"M5", Difficulty::Medium, M5_KEYS, 11, M5_CORR, 1}
};

static const PuzzleDef HARD_PUZZLES[] = {
    {"H1", Difficulty::Hard, H1_KEYS, 15, H1_CORR, 2},
    {"H2", Difficulty::Hard, H2_KEYS, 15, H2_CORR, 2},
    {"H3", Difficulty::Hard, H3_KEYS, 15, H3_CORR, 2},
    {"H4", Difficulty::Hard, H4_KEYS, 15, H4_CORR, 2},
    {"H5", Difficulty::Hard, H5_KEYS, 15, H5_CORR, 2}
};

int PuzzleBank::count(Difficulty diff)
{
    switch(diff)
    {
        case Difficulty::Easy: return 5;
        case Difficulty::Medium :return 5;
        case Difficulty::Hard: return 5;
        default:break;
    }
}

PuzzleDef PuzzleBank::get(Difficulty difficulty, int index)
{
    int n = count(difficulty);
    if (n <= 0)
        return EASY_PUZZLES[0];  // safe fallback

    // Clamp index into valid range
    if (index < 0) index = 0;
    if (index >= n) index = n - 1;

    switch (difficulty)
    {
    case Difficulty::Easy:
        return EASY_PUZZLES[index];
    case Difficulty::Medium:
        return MEDIUM_PUZZLES[index];
    case Difficulty::Hard:
        return HARD_PUZZLES[index];
    }

    // Final safety fallback (should never happen)
    return EASY_PUZZLES[0];
}


int PuzzleBank::randomIndex(Difficulty difficulty)
{
    int n = count(difficulty);
    if (n <= 0) return 0;
    return QRandomGenerator::global()->bounded(n); // [0, n)
}

PuzzleDef PuzzleBank::getRandom(Difficulty difficulty)
{
    return get(difficulty, randomIndex(difficulty));
} 



