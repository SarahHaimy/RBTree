#include <cell.h>
#ifndef RBTREE_H
#define RBTREE_H

enum Color
{
    RED,
    BLACK
};

template <typename T>
struct Node
{
    T data;
    Node<T> *leftChild;
    Node<T> *rightChild;
    Color color;
    Node<T> *parent;
};

template <typename T>
class RBTree
{
private:
    Node<T> *root;
    int nodeCount;

    Node<T> *search(const T &key);

    template <typename T>
    void RBTree<T>::leftRotate(Node<T> *x)
    {
        Node<T> *y;
        y = x->rightChild;

        x->rightChild = y->leftChild;
        if (y->leftChild != nullptr)
            y->leftChild->parent = x;

        y->parent = x->parent;

        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->leftChild)
            x->parent->leftChild = y;
        else
            x->parent->rightChild = y;

        y->leftChild = x;
        x->parent = y;
    }
    void RightRotate(Node<T> *x);
    void insertFixUp(Node<T> *x);
    void deleteFixUp(Node<T> *x);
    void deleteNode(Node<T> *x);
    void transplant(Node<T> *x, Node<T> *y);
    Node *minimum(Node<T> *x);

public:
    RBTree();
    bool contains(const T &key) const;
    void insert(const T &key);
    void erase(const T &key);
    int size() const;
};

#endif