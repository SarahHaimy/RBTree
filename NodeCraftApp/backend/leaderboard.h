#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QVector>
#include <QtWidgets/qmainwindow.h>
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
    Leaderboard(QWidget *parent = nullptr);
    ~Leaderboard();


private:
    QMainWindow *ui;
    RBTree<player> leaderboard;
    QString currentPlayerName;
    QString currentDifficulty;
    void addPlayerToLeaderboard(const QString& playerName, const QString& difficulty);
    void updateLeaderboardDisplay();
    void loadLeaderboard();
    void saveLeaderboard();
private slots:
    void on_loginButton_clicked();
    void on_finishButton_clicked();
};
#endif // MAINWINDOW_H
