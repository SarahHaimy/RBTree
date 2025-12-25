#pragma once
#include "PuzzleTypes.h"
#include "RBTree.h"


class treebuilder
{
    public:
    static RBTree<int> buildtree(const PuzzleDef& puzzle);
};