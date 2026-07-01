#include "treebuilder.h"
#include "CorruptionApplier.h"

RBTree<int>treebuilder:: buildtree(const PuzzleDef& puzzle)
{
    RBTree<int> tree;
    for(int i = 0; i < puzzle.keyCount; i++)
    {

        tree.insert(puzzle.keys[i]);
        
    }

    CorruptionApplier::applyAll(tree, puzzle);
    return tree;
}
