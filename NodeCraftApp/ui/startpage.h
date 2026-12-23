#ifndef STARTPAGE_H
#define STARTPAGE_H

#include <QMainWindow>
#include "player.h"
#include "homepage.h"
#include "leaderboard.h"

namespace Ui {
class startPage;
}

class startPage : public QMainWindow
{
    Q_OBJECT

public:
    explicit startPage(QWidget *parent = nullptr, Leaderboard* lb = nullptr);
    ~startPage();

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private slots:
    void on_StartButton_clicked();

private:
    Ui::startPage *ui;
    Leaderboard* leaderboard;   // reference to leaderboard
};

#endif // STARTPAGE_H
