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

    Node<T> *search(const T &key)
    {
        Node *locptr = root;
        while (locptr != 0)
        {
            if (item < locptr->data) // descend left
                locptr = locptr->left;

            else if (locptr->data < item) // descend right

                locptr = locptr->right;
            else
                break;
        }
        return locptr;
    };

    template <typename T>
    void leftRotate(Node<T> *x)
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

    template <typename T>
    void RightRotate(Node<T> *x)
    {
        Node<T> *y = x->left;
        x->left = y->right;
        if (y->right != nullptr)
        {
            y->right->parent = x;
        }
        y->parent = x->parent;
        if (x->parent == nullptr)
        {
            root = y;
        }
        else if (x == x->parent->right)
        {
            x->parent->right = y;
        }
        else
        {
            x->parent->left = y;
        }
        y->right = x;
        x->parent = y;
    }
    void insertFixUp(Node<T>* x) {

        void RBTree::insertFixUp(Node * newNode)
        {
         
            if (newNode == root)
            {
                root->Color = BLACK;
                return;
            }

            if (newNode->parent->Color == BLACK)
                return;

            while (newNode != root && newNode->parent->Color == RED)
            {
                
                Node* grandParent = parent->parent;

                //parent is leftchild
                if (parent == grandParent->leftChild)
                {
                    Node* uncle = grandParent->rightChild;

                   
                    if (uncle != nullptr && uncle->Color == RED)
                    {
                        //recolor

                        parent->Color = BLACK;
                        uncle->Color = BLACK;
                        grandParent->Color = RED;

                        newNode = grandParent;   //move upwards
                    }
                    else // uncle is black or null
                    {
                        //rotate
                        if (newNode == parent->rightChild)
                        {
                            newNode = parent;
                            leftRotate(newNode);
                        }

                        //recolor &rotate
                        parent->Color = BLACK;
                        grandParent->Color = RED;
                        RightRotate(grandParent);
                    }
                }

               //parent is rightchild
                else
                {
                    Node* uncle = grandParent->leftChild;

                    if (uncle != nullptr && uncle->Color == RED)
                    {
                        //recolor
                        parent->Color = BLACK;
                        uncle->Color = BLACK;
                        grandParent->Color = RED;

                        newNode = grandParent;
                    }
                    else //uncle is black or null
                    {
                        //rotate
                        if (newNode == parent->leftChild)
                        {
                            newNode = parent;
                            RightRotate(newNode);
                        }

                       //recolor &rotate
                        parent->Color = BLACK;
                        grandParent->Color = RED;
                        leftRotate(grandParent);
                    }
                }
            }

            root->Color = BLACK;
        }
    }


    void deleteFixUp(Node<T> *x);
    template <typename T>
    void insert(const T &key)
    {
        Node *newNode = new Node;
        newNode->data = key;
        newNode->leftChild = nullptr;
        newNode->rightChild = nullptr;
        newNode->parent = nullptr;
        newNode->Color = RED;
        Node *y = nullptr;
        Node *x = root;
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

    template <typename T>
    void deleteNode(Node<T> *x)
    {
        Node<T> *y = x;                 // node to be deleted
        Node<T> *child;                 // node will replace deleted one
        Color originalColor = y->color; // Save color to know if fixing is needed
        if (x->left == nullptr)
        { // no left child
            child = x->right;
            transplant(x, x->right);
        }
        else if (x->right == nullptr)
        {
            child = x->left;
            transplant(x, x->left);
        }
        else
        {
            y = minimum(x->right);
            originalColor = y->color;
            child = y->right;

            if (y->parent == x)
            {
                if (child != nullptr)
                    child->parent = y;
            }
            else
            {
                transplant(y, y->right);
                y->right = x->right;
                y->right->parent = y;
            }

            transplant(x, y);
            y->left = x->left;
            y->left->parent = y;
            y->color = x->color;
        }
        delete x;
        if (originalColor == BLACK)
        {
            fixDelete(child);
        }
    }

    void transplant(Node<T> *x, Node<T> *y);
    Node *minimum(Node<T> *x)
    {
        Node *r = x;
        while (r->leftChild != null)
        {
            r = r->leftChild;
        }
        return r;
    };
    Node *maximum(Node<T> *x)
    {
        Node *r = x;
        while (r->rightChild != null)
        {
            r = r->rightChild;
        }
        return r;
    };

public:
    RBTree();
    template <typename T>
    bool RBTree<T> contains(const T &item) const
    {
        Node *locptr = root;
        while (locptr != 0)
        {
            if (item < locptr->data) // descend left
                locptr = locptr->left;

            else if (locptr->data < item) // descend right

                locptr = locptr->right;
            else
                // item found

                return true;
        }
        return false;
    };
    void insert(const T &key)
    {
        insert(const T &key);
    };
    void erase(const T &key)
    {
        node *b = search(const T7 key);
        deleteNode(b);
    };
    int size() const
    {
        return nodeCount;
    };
};

#endif