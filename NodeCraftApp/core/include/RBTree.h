enum Color
{
    RED,
    BLACK
};

template <typename T>
struct Node
{
    T data;
    Node<T>* leftChild;
    Node<T>* rightChild;
    Color color;              
    Node<T>* parent;
};

template <typename T>
class RBTree
{
private:
    Node<T>* root;
    int nodeCount;

    static Node<T>* nil;

    Node<T>* search(const T& key)
    {
        Node<T>* locptr = root;
        while (locptr != nil)
        {
            if (key < locptr->data)
                locptr = locptr->leftChild;
            else if (locptr->data < key)
                locptr = locptr->rightChild;
            else
                break;
        }
        return locptr;
    }

    void leftRotate(Node<T>* x)
    {
        Node<T>* y = x->rightChild;
        x->rightChild = y->leftChild;
        if (y->leftChild != nil)
            y->leftChild->parent = x;

        y->parent = x->parent;

        if (x->parent == nil)
            root = y;
        else if (x == x->parent->leftChild)
            x->parent->leftChild = y;
        else
            x->parent->rightChild = y;

        y->leftChild = x;
        x->parent = y;
    }

    void rightRotate(Node<T>* x)
    {
        Node<T>* y = x->leftChild;
        x->leftChild = y->rightChild;
        if (y->rightChild != nil)
            y->rightChild->parent = x;

        y->parent = x->parent;

        if (x->parent == nil)
            root = y;
        else if (x == x->parent->rightChild)
            x->parent->rightChild = y;
        else
            x->parent->leftChild = y;

        y->rightChild = x;
        x->parent = y;
    }

    void insertFixUp(Node<T>* newNode)
    {
        while (newNode != root && newNode->parent->color == RED)
        {
            Node<T>* parent = newNode->parent;
            Node<T>* grandParent = parent->parent;

            if (parent == grandParent->leftChild)
            {
                Node<T>* uncle = grandParent->rightChild;

                if (uncle != nil && uncle->color == RED)
                {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandParent->color = RED;
                    newNode = grandParent;
                }
                else
                {
                    if (newNode == parent->rightChild)
                    {
                        newNode = parent;
                        leftRotate(newNode);
                        parent = newNode->parent;
                        grandParent = parent->parent;
                    }

                    parent->color = BLACK;
                    grandParent->color = RED;
                    rightRotate(grandParent);
                }
            }
            else
            {
                Node<T>* uncle = grandParent->leftChild;

                if (uncle != nil && uncle->color == RED)
                {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandParent->color = RED;
                    newNode = grandParent;
                }
                else
                {
                    if (newNode == parent->leftChild)
                    {
                        newNode = parent;
                        rightRotate(newNode);
                        parent = newNode->parent;
                        grandParent = parent->parent;
                    }

                    parent->color = BLACK;
                    grandParent->color = RED;
                    leftRotate(grandParent);
                }
            }
        }

        root->color = BLACK;
    }

    void deleteFixUp(Node<T>* x)
    {
        while (x != root && x->color == BLACK)
        {
            Node<T>* w;

            if (x == x->parent->leftChild)
            {
                w = x->parent->rightChild;

                if (w->color == RED)
                {
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->rightChild;
                }

                if (w->leftChild->color == BLACK && w->rightChild->color == BLACK)
                {
                    w->color = RED;
                    x = x->parent;
                }
                else
                {
                    if (w->rightChild->color == BLACK)
                    {
                        w->leftChild->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = x->parent->rightChild;
                    }

                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->rightChild->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            }
            else
            {
                w = x->parent->leftChild;

                if (w->color == RED)
                {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->leftChild;
                }

                if (w->leftChild->color == BLACK && w->rightChild->color == BLACK)
                {
                    w->color = RED;
                    x = x->parent;
                }
                else
                {
                    if (w->leftChild->color == BLACK)
                    {
                        w->rightChild->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = x->parent->leftChild;
                    }

                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->leftChild->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }

        x->color = BLACK;
    }

    void insertNode(const T& key)
    {
        Node<T>* newNode = new Node<T>;
        newNode->data = key;
        newNode->leftChild = nil;
        newNode->rightChild = nil;
        newNode->parent = nil;
        newNode->color = RED;

        Node<T>* y = nil;
        Node<T>* x = root;

        while (x != nil)
        {
            y = x;
            if (key < x->data)
                x = x->leftChild;
            else
                x = x->rightChild;
        }

        newNode->parent = y;

        if (y == nil)
            root = newNode;
        else if (key < y->data)
            y->leftChild = newNode;
        else
            y->rightChild = newNode;

        insertFixUp(newNode);
        nodeCount++;
    }

    bool checkRedRed(Node<T>* node) const
    {
        if (node == nil)
        return true;

        if (node->color == RED &&
        node->parent != nil // dih 3ashan avoid eni a5od elroot 
        && node->parent->color == RED)
        return false;

    return checkRedRed(node->leftChild) &&checkRedRed(node->rightChild);
    }

    bool checkBlackHeight(Node<T>* node, int blackCount, int& expected) const
    {
        if (node->color == BLACK)
        blackCount++;

    if (node == nil)
    {
        if (expected == -1)
            expected = blackCount;
        return blackCount == expected;
    }

    return checkBlackHeight(node->leftChild, blackCount, expected) //evaluate all left if true evaluate right 
    &&
    checkBlackHeight(node->rightChild, blackCount, expected);
    }



public:
    RBTree()
    {
        if (nil == nullptr)
        {
            nil = new Node<T>();
            nil->color = BLACK;
            nil->leftChild = nil;
            nil->rightChild = nil;
            nil->parent = nullptr;
        }
        root = nil;
        nodeCount = 0;
    }

    void insert(const T& key)
    {
        insertNode(key);
    }

    Node<T>* findNode(const T& key) { return search(key); }
    Node<T>* getRoot() const { return root; }
    Node<T>* getNil() const { return nil; }

    bool RBTreeValidator()
    {
        if(root==nil) return;

        if(root->color==Red) return false;

        if(!(checkRedRed(root))) return false;

        int expectedBlackHeight = -1;
        if (!checkBlackHeight(root, 0, expectedBlackHeight))
        return false;

    return true;


    }

bool rotateLeftAtKey(int key)
{
    Node <int> * x = search(key);
    if(x==nil) return false;
    if(x->rightChild==nil)return false;
    else leftRotate(x);
    return true;

}
bool rotateRightAtKey(int key)
{
    Node <int> * x = searc(key);
    if(x==nil) return false;
    if(x->leftChild=nil)return false;
    else rightRotate(x);
    return true;
}
bool recolorKey(int key, Color c)
{
    Node<T>* x = search(key);
    if (x == nil) return false; 
    x->color = c;
    return true;
}
;

};

template <typename T>
Node<T>* RBTree<T>::nil = nullptr;
