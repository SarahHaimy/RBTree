#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <QMainWindow>
#include <QVector>
#include "RBTree.h"
#include "player.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Leaderboard;
}
QT_END_NAMESPACE

class Leaderboard : public QMainWindow
{
    Q_OBJECT

public:
    explicit Leaderboard(QWidget* parent = nullptr);
    void addPlayerToLeaderboard(const player& player);
    ~Leaderboard();

private:
    Ui::Leaderboard* ui;
    RBTree<player> leaderboardTree;
    QString currentPlayerName;
    QString currentDifficulty;
    void updateLeaderboardDisplay();
    void loadLeaderboard();
    void saveLeaderboard();

private slots:
};

#endif
