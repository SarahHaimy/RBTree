#include "CorruptionApplier.h"
#include "RBTree.h"   

void CorruptionApplier::applyAll(RBTree<int>& tree, const PuzzleDef& puzzle)
{
    for (int i = 0; i < puzzle.corruptionCount; ++i)
        applyOne(tree, puzzle.corruptions[i]);
}

void CorruptionApplier::applyOne(RBTree<int>& tree, const Corruption& c)
{
    Node<int>* root = tree.getRoot();
    Node<int>* nil  = tree.getNil();
    if (root == nil) return;

    switch (c.type)
    {
    case CorruptionType::RootRed:
        root->color = RED;
        return;

    case CorruptionType::RedRedWithParent:
    {
        Node<int>* x = tree.findNode(c.keyA);
        if (x == nil) return;
        if (x == root) return;
        if (x->parent == nil) return;

        x->color = RED;
        x->parent->color = RED;
        return;
    }

    case CorruptionType::BlackHeight:
    {
        Node<int>* x = tree.findNode(c.keyA);
        if (x == nil) return;

        
        if (x->color == BLACK) x->color = RED;
        else x->color = BLACK;

        return;
    }
    }
}
