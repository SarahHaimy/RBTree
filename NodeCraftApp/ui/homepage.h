#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>
#include <QMainWindow>
#include "GameSession.h"
#include "ui_homepage.h"

class homepage : public QMainWindow
{
    Q_OBJECT  // Required for signals/slots

public:
    explicit homepage(GameSession* session, QWidget *parent = nullptr);
    ~homepage();

private:
    Ui::homepage *ui;
    GameSession* currentSession;

private slots:
    void easyClicked(bool checked = false);
    void mediumClicked(bool checked = false);
    void hardClicked(bool checked = false);
};

#endif // HOMEPAGE_H
