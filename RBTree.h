// this will contain node struct color enum and RBclass(method declarations)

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
    Node<T> *RightChild;
    Color color;
    Node<T> *parent;
};

template <typename T>
class RBTree
{
private:
    Node<T> *root;
    int nodeCout;

    Node<T> *search(const T &key);
    void leftRotate(Node<T> *x);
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