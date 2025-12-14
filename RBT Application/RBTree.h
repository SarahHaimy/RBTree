//this will contain node struct color enum and RBclass(method declarations)

#include<cell.h>
#ifndef RBTREE_H
#define RBTREE_H

enum color
    {
        RED,
        BLACK
    };


struct Node 
    {
        struct cell data;
        Node *leftChild;
        Node *RightChild;
        color Color;
        Node *parent;
    };

class RBTree
    {
        private:
        Node *root;
        int nodeCout;

        Node* search (const cell& key);
        void leftRotate(Node *x);
        void RightRotate(Node *x);
        void insertFixUp(Node *x);
        void deleteFixUp(Node *x);
        void deleteNode(Node *x);
        void transplant(Node *x, Node *y);
        Node* minimum(Node * x);

        public:
            RBTree();
            bool contains(const cell& key) const;
            void insert(const cell& key);
            void erase(const cell& key);
            int size() const;
    };

    #endif