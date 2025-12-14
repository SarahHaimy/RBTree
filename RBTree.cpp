// RBTree.cpp
#include "RBTree.h"

// ===== Constructor & Basic Methods =====

RBTree::RBTree()
{
    // TODO: initialize root and nodeCout
}

int RBTree::size() const
{
    // TODO: return nodeCout;
}

Node* RBTree::search(const cell& key)
{
    // TODO: implement BST search and return Node* or nullptr
}

bool RBTree::contains(const cell& key) const
{
    // TODO: use search (but search is non-const, so you'll need a workaround or cast)
}

void RBTree::insert(const cell& key)
{
    // TODO: BST insert + insertFixUp
}

// ===== Rotations =====

void RBTree::leftRotate(Node* x)
{
    Node * y;
    y=x->RightChild;
    x->RightChild = y->leftChild;
    if(y->leftChild != nullptr)
        y->leftChild->parent=x;
    y->parent = x->parent;
    if(x->parent==nullptr)
        root = y;
    else if (x==x->parent->leftChild)
        x->parent->leftChild=y;
    else
        x->parent->RightChild=y;

    y->leftChild = x;
    x->parent=y;
}

void RBTree::RightRotate(Node* x)
{
    // TODO: implement RIGHT rotation
}

// ===== Insert Fixup =====

void RBTree::insertFixUp(Node* x)
{
    // TODO: insert fixup logic using leftRotate / RightRotate and recoloring
}

// ===== Deletion & Helpers =====

void RBTree::erase(const cell& key)
{
    // TODO: find node with this key and call deleteNode
}

void RBTree::deleteNode(Node* x)
{
    // TODO: BST delete + transplant + deleteFixUp
}

void RBTree::deleteFixUp(Node* x)
{
    // TODO: restore red-black properties after deletion using rotations + recoloring
}

void RBTree::transplant(Node* x, Node* y)
{
    // TODO: replace subtree rooted at x with subtree rooted at y
}

Node* RBTree::minimum(Node* x)
{
    // TODO: return the node with minimum key in subtree rooted at x
}
