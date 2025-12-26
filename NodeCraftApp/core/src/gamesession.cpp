#include "GameSession.h"

// ------------------------------
// Memory cleanup helpers
// ------------------------------
void GameSession::destroySubtree(Node<int>* node, Node<int>* nil)
{

    if(node==nil) return;
    destroySubtree(node->leftChild,nil);
    destroySubtree(node->rightChild,nil);
    delete node;

}

void GameSession::clearTree()
{

    if(!current_tree)return;

    Node<int>* root= current_tree->getRoot();
    Node<int>* nil = current_tree->getNil();

    destroySubtree(root,nil);
    delete current_tree;
    current_tree=nullptr;


}


GameSession::GameSession()
{
    CurrentPlayer= nullptr;
    diff=Difficulty::Easy;
    active=false;
    moves=0;
    current_tree=nullptr;
    
}

GameSession::~GameSession()
{
    
    clearTree();
}

// ------------------------------
// 
// ------------------------------
void GameSession::setPlayer(player* p)
{
    // TODO:
    p= CurrentPlayer;
}

bool GameSession::hasPlayer() const
{
    // TODO:
    // - Return true if player != nullptr
    if(CurrentPlayer!=nullptr)
    return true;
}

// ------------------------------
// Status / getters
// ------------------------------
bool GameSession::isActive() const
{
    return active;
}

int GameSession::getMoves() const
{
    return moves;
}

Difficulty GameSession::getDifficulty() const
{

    return diff;
}

string GameSession::puzzleId() const
{
    return currentpuzzle.id;
}

const RBTree<int>* GameSession::getTree() const
{
    return current_tree;
}

// ------------------------------
// Start / End puzzle
// ------------------------------
bool GameSession::startRandomPuzzle(Difficulty d)
{
    // TODO:
    // - If no player → return false
        if(!CurrentPlayer) return false;
        clearTree();
        diff=d;
        currentpuzzle=PuzzleBank::getRandom(d);
        RBTree<int>NewTree=treebuilder::buildtree(currentpuzzle);
        current_tree = new RBTree<int>(NewTree);
        moves=0;
        active=true;


}

void GameSession::endPuzzle()
{
        active =false;
        clearTree();

}

// ------------------------------
// Validation / Win
// ------------------------------
bool GameSession::validate() const
{
    // TODO:
    if(!active || !current_tree) return false;
    
    else return current_tree->RBTreeValidator();
}

bool GameSession::tryFinish()
{
    // TODO:
    if(!active || !current_tree ||!CurrentPlayer) return false;

    if(validate)
    {
        CurrentPlayer->addScore(diff);
        active=false;
        return true;
    }
    else return false;
    
}


bool GameSession::rotateLeft(int key)
{
    if (!active || !current_tree) return false;

    // You will implement this in RBTree public API
    bool ok = current_tree->rotateLeftAtKey(key);
    if (ok) moves++;
    return ok;
}

bool GameSession::rotateRight(int key)
{
    if (!active || !current_tree) return false;

    bool ok = current_tree->rotateRightAtKey(key);
    if (ok) moves++;
    return ok;
}

bool GameSession::recolorRed(int key)
{
    if (!active || !current_tree) return false;

    bool ok = current_tree->recolorKey(key, Color::RED);
    if (ok) moves++;
    return ok;
}

bool GameSession::recolorBlack(int key)
{
    if (!active || !current_tree) return false;

    bool ok = current_tree->recolorKey(key, Color::BLACK);
    if (ok) moves++;
    return ok;
}
