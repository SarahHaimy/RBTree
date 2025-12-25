#pragma once
#include "PuzzleTypes.h"

// forward declarations to avoid heavy includes here
template <typename T> class RBTree;
template <typename T> struct Node;

class CorruptionApplier
{
public:
    static void applyAll(RBTree<int>& tree, const PuzzleDef& puzzle);
    static void applyOne(RBTree<int>& tree, const Corruption& c);
};
