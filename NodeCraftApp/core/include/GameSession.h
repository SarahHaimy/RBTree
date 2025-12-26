#include "player.h"
#include <string>
#include "RBTree.h"
#include "PuzzleTypes.h"
#include "treebuilder.h"
#include"corruptionapplier.h"
#include "puzzlebank.h"
using namespace std;

class GameSession
{
    private:
    
    player* CurrentPlayer;
    Difficulty diff;
    PuzzleDef currentpuzzle;
    int moves;
    int PointsGained;
    bool active;
    RBTree<int>*current_tree;
        static void destroySubtree(Node<int>* node, Node<int>* nil);
    void clearTree();

    public:

    GameSession();
    ~GameSession();

    // Player
    void setPlayer(player* p);
    bool hasPlayer() const;

    // Status
    bool isActive() const;
    int getMoves() const;
    Difficulty getDifficulty() const;
    string puzzleId() const;

    // Access tree (for GUI drawing)
    const RBTree<int>* getTree() const;

    // Start/End
    bool startRandomPuzzle(Difficulty d);
    void endPuzzle();

    // Validation / Win
    bool validate() const;
    bool tryFinish();

    // Actions (buttons)
    bool rotateLeft(int key);
    bool rotateRight(int key);
    bool recolorRed(int key);
    bool recolorBlack(int key);
};




    

