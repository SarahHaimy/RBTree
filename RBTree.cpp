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

    void insertFixUp(Node<T>* x) {
       
        if (newNode == root)
        {
            root->Color = BLACK;
            return;
        }

        if (x->parent->Color == BLACK)
            return;

        while (newNode != root && newNode->parent->Color == RED) {
            Node<T>* grandparent = parent->parent;
            //parent is leftchild
            if (parent == grandParent->leftChild)
            {
                Node* uncle = grandParent->rightChild;
                if (uncle != nullptr && uncle->Color == RED) {
                    parent->Color = BLACK;
                    uncle->Color = BLACK;
                    grandParent->Color = RED;
                    newnode = grandParent;
                }


            
                else 
                {
                    if (newNode == parent->rightChild)
                    {
                    newNode = parent;
                    leftRotate(newNode);
                    }
                parent->Color = BLACK;
                grandParent->Color = RED;
                RightRotate(grandParent);

                }
            }
            //parent is rightchild
            else {

                Node* uncle = grandParent->leftChild;
                if (uncle != nullptr && uncle->Color == RED) {
                    parent->Color = BLACK;
                    uncle->Color = BLACK;
                    grandParent->Color = RED;
                    newnode = grandParent;
                }
                else 
                { 
                    if (newNode == parent->leftChild)
                    {
                        newNode = parent;
                        RightRotate(newNode);
                    }

           
                    parent->Color = BLACK;
                    grandParent->Color = RED;
                    leftRotate(grandParent);

                }

            }
        }
        root->Color = BLACK;
    }


    void deleteFixUp(Node<T> *x);

    void deleteNode(Node<T> *x);
    void transplant(Node<T> *x, Node<T> *y);
    Node *minimum(Node<T> *x);

public:
    RBTree();
    bool contains(const T &key) const;
    void insert(const T& key) {
        Node* newNode = new Node;
        newNode->data = key;
        newNode->leftChild = nullptr;
        newNode->rightChild = nullptr;
        newNode->parent = nullptr;
        newNode->Color = RED;

        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr)
        {
            y = x;
            if (key < x->data)
                x = x->leftChild;
            else
                x = x->rightChild;
        }

        newNode->parent = y;

        if (y == nullptr)
            root = newNode;
        else if (key < y->data)
            y->leftChild = newNode;
        else
            y->rightChild = newNode;


        insertFixUp(newNode);
        nodeCount++;

    }
    void erase(const T &key);
    int size() const;
};

#endif