#include "GameSession.h"
#include <QDebug>

GameSession::GameSession(QObject* parent)
    : QObject(parent),
    CurrentPlayer(nullptr),
    diff(Difficulty::Easy),
    moves(0),
    PointsGained(0),
    active(false),
    current_tree(nullptr)
{
}

GameSession::~GameSession()
{
    clearTree();
    clearKeyTracking();
}

// ------------------- Player -------------------
void GameSession::setPlayer(player* p)
{
    CurrentPlayer = p;
}

bool GameSession::hasPlayer() const
{
    return CurrentPlayer != nullptr;
}

// ------------------- Status -------------------
bool GameSession::isActive() const { return active; }
int GameSession::getMoves() const { return moves; }
int GameSession::getScore() const { return CurrentPlayer ? CurrentPlayer->getScore() : 0; }
player* GameSession::getPlayer() const
{
    return CurrentPlayer;
}

Difficulty GameSession::getDifficulty() const { return diff; }
QString GameSession::puzzleIdQ() const { return QString::fromStdString(currentpuzzle.id); }

// ------------------- Tree access -------------------
RBTree<int> *GameSession::getTree() { return current_tree; }

// ------------------- Start/End puzzle -------------------
bool GameSession::startRandomPuzzle(Difficulty d)
{
    if (!CurrentPlayer) return false;

    clearTree();
    clearKeyTracking();
    diff = d;
    currentpuzzle = PuzzleBank::getRandom(d);

    if (diff == Difficulty::Hard)
    {
        
        current_tree = new RBTree<int>();
        totalKeys = currentpuzzle.keyCount;
        usedKeys = 1;
        keyUsed = new bool[totalKeys];
        for (int i = 0; i < totalKeys; ++i)
            keyUsed[i] = false;
    }
    else
    {
        
        RBTree<int> built = treebuilder::buildtree(currentpuzzle);
        current_tree = new RBTree<int>(built);
    }
    moves = 0;
    active = true;

    emit activeChanged();
    emit puzzleChanged();
    emit movesChanged();
    emit scoreChanged();

    return true;
}

void GameSession::endPuzzle()
{
    active = false;
    clearTree();
    clearKeyTracking();
    emit activeChanged();
}

// ------------------- Validation / Win -------------------
bool GameSession::validate() const
{
    if (!active || !current_tree) return false;
    return current_tree->RBTreeValidator();
}

bool GameSession::tryFinish()
{
    if (!active || !current_tree || !CurrentPlayer) return false;

    if (diff == Difficulty::Hard)
    {
        if (usedKeys != totalKeys)
            return false;
    }

    if (validate()) {
        CurrentPlayer->addScore(diff);
        active = false;
        emit activeChanged();
        emit scoreChanged();
        return true;
    }
    return false;
}

// ------------------- Actions -------------------
bool GameSession::rotateLeft(int key)
{
    if (!active || !current_tree) return false;
    bool ok = current_tree->rotateLeftAtKey(key);
    if (ok) { moves++; emit movesChanged(); }
    return ok;
}

bool GameSession::rotateRight(int key)
{
    if (!active || !current_tree) return false;
    bool ok = current_tree->rotateRightAtKey(key);
    if (ok) { moves++; emit movesChanged(); }
    return ok;
}

bool GameSession::recolorRed(int key)
{
    if (!active || !current_tree) return false;
    bool ok = current_tree->recolorKey(key, Color::RED);
    if (ok) { moves++; emit movesChanged(); }
    return ok;
}

bool GameSession::recolorBlack(int key)
{
    if (!active || !current_tree) return false;
    bool ok = current_tree->recolorKey(key, Color::BLACK);
    if (ok) { moves++; emit movesChanged(); }
    return ok;
}

int GameSession::findKeyIndex(int key) const
{

    for (int i = 0; i < totalKeys; ++i)
    {
        if (currentpuzzle.keys[i] == key)
            return i;
    }
    return -1; 
}

bool GameSession::markKeyUsedOrReject(int key)
{
    if (diff != Difficulty::Hard) return true; 

    int idx = findKeyIndex(key);
    if (idx < 0) return false;         
    if (keyUsed[idx]) return false;    

    keyUsed[idx] = true;
    usedKeys++;
    return true;
}


void GameSession::clearKeyTracking()
{
    delete [] keyUsed;
    keyUsed = nullptr;
        totalKeys = 0;
    usedKeys = 0;
}

bool GameSession::createRoot(int key)
{
    if (!active || !current_tree || diff != Difficulty::Hard)
        return false;
    
    if(!(markKeyUsedOrReject(key))) return false;

    bool ok = current_tree->createRootManually(key, Color::RED);
    if (ok) { moves++; emit movesChanged(); }
    return ok;
}

bool GameSession::insertLeft(int parentKey, int childKey)
{
    if (!active || !current_tree || diff != Difficulty::Hard)
        return false;
    
    if (!markKeyUsedOrReject(childKey))
        return false;

    bool ok = current_tree->insertLeftChildManually(
        parentKey, childKey, Color::RED
    );
    if (ok) { moves++; emit movesChanged(); }
    return ok;
}

bool GameSession::insertRight(int parentKey, int childKey)
{
    if (!active || !current_tree || diff != Difficulty::Hard)
        return false;

    if (!markKeyUsedOrReject(childKey))return false;
    bool ok = current_tree->insertRightChildManually(
        parentKey, childKey, Color::RED
    );
    if (ok) { moves++; emit movesChanged(); }
    return ok;
}


// ------------------- Tree memory helpers -------------------


void GameSession::clearTree()
{
    if (!current_tree) return;
    current_tree->clear();
    delete current_tree;
    current_tree = nullptr;
}

PuzzleDef GameSession::getCurrentPuzzle()
{
    return currentpuzzle;
}

