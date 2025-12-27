#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>
#include "ui_homepage.h"
#include "player.h"

class homepage : public QWidget
{
    Q_OBJECT  // Required for signals/slots

public:
    explicit homepage(player* p, QWidget *parent = nullptr);
    ~homepage();

private:
    Ui::homepage *ui;
    player* currentPlayer;

private slots:
    void easyClicked(bool checked = false);
    void mediumClicked(bool checked = false);
    void hardClicked(bool checked = false);
};

#endif // HOMEPAGE_H
