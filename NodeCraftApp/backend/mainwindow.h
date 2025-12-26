#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QVector>
#include "RBTree.h"
#include "Player.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


private:
    Ui::MainWindow *ui;
    RBTree<Player> leaderboard;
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
