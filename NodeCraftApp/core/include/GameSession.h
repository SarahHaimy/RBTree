#pragma once
#include <QObject>
#include <QString>
#include "player.h"
#include "RBTree.h"
#include "PuzzleTypes.h"
#include "treebuilder.h"
#include "corruptionapplier.h"
#include "puzzlebank.h"

class GameSession : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int moves READ getMoves NOTIFY movesChanged)
    Q_PROPERTY(int score READ getScore NOTIFY scoreChanged)
    Q_PROPERTY(bool active READ isActive NOTIFY activeChanged)
    Q_PROPERTY(QString puzzleIdQ READ puzzleIdQ NOTIFY puzzleChanged)

public:
    explicit GameSession(QObject* parent = nullptr);
    ~GameSession();

    // Player
    Q_INVOKABLE void setPlayer(player* p);
    Q_INVOKABLE bool hasPlayer() const;

    // Status
    Q_INVOKABLE bool isActive() const;
    Q_INVOKABLE int getMoves() const;
    Q_INVOKABLE int getScore() const;
    Q_INVOKABLE player* getPlayer() const;
    Q_INVOKABLE Difficulty getDifficulty() const;
    Q_INVOKABLE QString puzzleIdQ() const;

    // Access tree
    RBTree<int>* getTree();

    // Start/End
    Q_INVOKABLE bool startRandomPuzzle(Difficulty d);
    Q_INVOKABLE void endPuzzle();

    // Validation / Win
    Q_INVOKABLE bool validate() const;
    Q_INVOKABLE bool tryFinish();

    // Actions
    Q_INVOKABLE bool rotateLeft(int key);
    Q_INVOKABLE bool rotateRight(int key);
    Q_INVOKABLE bool recolorRed(int key);
    Q_INVOKABLE bool recolorBlack(int key);

    // Hard mode: manual build 
    Q_INVOKABLE bool createRoot(int key);
    Q_INVOKABLE bool insertLeft(int parentKey, int childKey);
    Q_INVOKABLE bool insertRight(int parentKey, int childKey);

    PuzzleDef getCurrentPuzzle();



signals:
    void movesChanged();
    void scoreChanged();
    void activeChanged();
    void puzzleChanged();

private:
    player* CurrentPlayer;
    Difficulty diff;
    PuzzleDef currentpuzzle;
    int moves;
    int PointsGained;
    bool active;
    RBTree<int>* current_tree;
    int totalKeys = 0;
    int usedKeys = 0;
    bool* keyUsed = nullptr;

    int findKeyIndex(int key) const;
    bool markKeyUsedOrReject(int key);
    void clearKeyTracking();


    
    void clearTree();
};
