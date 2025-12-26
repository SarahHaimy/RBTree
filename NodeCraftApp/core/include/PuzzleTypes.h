#pragma once
#include <string>
using namespace std;


// -----------------------------
// Difficulty levels
// -----------------------------
enum class Difficulty
{
    Easy,
    Medium,
    Hard
}; 

// -----------------------------
// Corruption types (violations)
// IMPORTANT: We define them in a way that does NOT require
// knowing parent-child relationships at design time.
// -----------------------------
enum class CorruptionType
{
    RootRed,          // Force root to RED (violates "root must be black")
    RedRedWithParent, // Take node keyA, force it + its parent to RED (creates red-red)
    BlackHeight       // Recolor node keyA (usually BLACK->RED) to break black height
};

// -----------------------------
// One corruption instruction
// Semantics:
// - RootRed:          keyA/keyB ignored
// - RedRedWithParent: keyA = target node (must not be root)
// - BlackHeight:      keyA = target node to recolor
// -----------------------------
struct Corruption
{
    CorruptionType type = CorruptionType::RootRed;
    int keyA = 0;
    
};

// -----------------------------
// Puzzle definition (NO STL, NO QVector)
// We store static arrays + counts:
// - keys/keyCount: insertion order to build base RBTree
// - corruptions/corruptionCount: list of corruptions to apply after building
// -----------------------------
struct PuzzleDef
{
    string id;
    Difficulty difficulty = Difficulty::Easy;

    const int* keys = nullptr;
    int keyCount = 0;

    const Corruption* corruptions = nullptr;
    int corruptionCount = 0;
};

// Optional helper (useful for debug/UI)
inline string difficultyToString(Difficulty d)
{
    switch (d)
    {
    case Difficulty::Easy:   return "Easy";
    case Difficulty::Medium: return "Medium";
    case Difficulty::Hard:   return "Hard";
    }
    return "Unknown";
}
