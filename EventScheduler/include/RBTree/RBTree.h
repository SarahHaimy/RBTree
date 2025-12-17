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
        Node<T> *locptr = root;
        while (locptr != 0)
        {
            if (key < locptr->data) // descend left
                locptr = locptr->leftChild;

            else if (locptr->data < key) // descend right

                locptr = locptr->rightChild;
            else
                break;
        }
        return locptr;
    }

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

    void rightRotate(Node<T> *x)
    {
        Node<T> *y = x->leftChild;
        x->leftChild = y->rightChild;
        if (y->rightChild != nullptr)
        {
            y->rightChild->parent = x;
        }
        y->parent = x->parent;
        if (x->parent == nullptr)
        {
            root = y;
        }
        else if (x == x->parent->rightChild)
        {
            x->parent->rightChild = y;
        }
        else
        {
            x->parent->leftChild = y;
        }
        y->rightChild = x;
        x->parent = y;
    }

    void insertFixUp(Node<T> *newNode)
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
            Node<T> *grandParent = newNode->parent->parent;
            // parent is leftchild
            if (parent == grandParent->leftChild)
            {
                Node<T> *uncle = grandParent->rightChild;
                if (uncle != nullptr && uncle->Color == RED)
                {
                    // recolor
                    parent->Color = BLACK;
                    uncle->Color = BLACK;
                    grandParent->Color = RED;

                    newNode = grandParent; // move upwards
                }
                else // uncle is black or null
                {
                    // rotate
                    if (newNode == parent->rightChild)
                    {
                        newNode = parent;
                        leftRotate(newNode);
                    }
                    // recolor &rotate
                    parent->Color = BLACK;
                    grandParent->Color = RED;
                    rightRotate(grandParent);
                }
            }
            // parent is rightchild
            else
            {
                Node<T> *uncle = grandParent->leftChild;

                if (uncle != nullptr && uncle->Color == RED)
                {
                    // recolor
                    parent->Color = BLACK;
                    uncle->Color = BLACK;
                    grandParent->Color = RED;

                    newNode = grandParent;
                }
                else // uncle is black or null
                {
                    // rotate
                    if (newNode == parent->leftChild)
                    {
                        newNode = parent;
                        rightRotate(newNode);
                    }

                    // recolor &rotate
                    parent->Color = BLACK;
                    grandParent->Color = RED;
                    leftRotate(grandParent);
                }
            }
        }
        root->Color = BLACK;
    }

    void deleteFixUp(Node<T> *x);

    void insertNode(const T &key)
    {
        Node<T> *newNode = new Node<T>;
        newNode->data = key;
        newNode->leftChild = nullptr;
        newNode->rightChild = nullptr;
        newNode->parent = nullptr;
        newNode->Color = RED;
        Node<T> *y = nullptr;
        Node<T> *x = root;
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

    void deleteNode(Node<T> *x)
    {
        Node<T> *y = x;
        Node<T> *child;
        Color originalColor = y->color;
        if (x->leftChild == nullptr)
        {
            child = x->rightChild;
            transplant(x, x->rightChild);
        }
        else if (x->rightChild == nullptr)
        {
            child = x->leftChild;
            transplant(x, x->leftChild);
        }
        else
        {
            y = findMinimum(x->rightChild);
            originalColor = y->color;
            child = y->rightChild;
            if (y->parent == x)
            {
                if (child != nullptr)
                    child->parent = y;
            }
            else
            {
                transplant(y, y->rightChild);
                y->rightChild = x->rightChild;
                y->rightChild->parent = y;
            }

            transplant(x, y);
            y->leftChild = x->leftChild;
            y->leftChild->parent = y;
            y->color = x->color;
        }
        delete x;
        if (originalColor == BLACK)
        {
            fixDelete(child);
        }
    }

    void transplant(Node<T> *x, Node<T> *y)
    {
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->leftChild)
            x->parent->leftChild = y;
        else
            x->parent->rightChild = y;
        if (y != nullptr)
            y->parent = x->parent;
    }

    Node<T> *findMinimum() const
    {
        Node<T> *r = root;
        while (r->leftChild != nullptr)
        {
            r = r->leftChild;
        }
        return r;
    }

public:
    RBTree();
    bool contains(const T &key) const
    {
        Node<T> *locptr = root;
        while (locptr != 0)
        {
            if (key < locptr->data) // descend left
                locptr = locptr->leftChild;
            else if (locptr->data < key) // descend right
                locptr = locptr->rightChild;
            else
                return true;
        }
        return false;
    }

    void insert(const T &key)
    {
        insertNode(key);
    }

    void erase(const T &key)
    {
        Node<T> *b = search(const T &key);
        deleteNode(b);
    }

    int size() const
    {
        return nodeCount;
    }

    Node<T> *minimum() const
    {
        return findMinimum();
    }
};