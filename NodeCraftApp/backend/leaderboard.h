#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <QMainWindow>
#include <QVector>
#include "RBTree.h"
#include "Player.h"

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
    ~Leaderboard();

private:
    Ui::Leaderboard* ui;
    RBTree<Player> leaderboardTree;
    QString currentPlayerName;
    QString currentDifficulty;
    void addPlayerToLeaderboard(const Player& player);
    void updateLeaderboardDisplay();                    
    void loadLeaderboard();                             
    void saveLeaderboard();                             

private slots:
    void on_loginButton_clicked();
    void on_finishButton_clicked();
};

#endif
