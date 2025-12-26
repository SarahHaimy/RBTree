#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#include <QMainWindow>

namespace Ui {
class gameplay;
}

class gameplay : public QMainWindow
{
    Q_OBJECT

public:
    explicit gameplay(QWidget *parent = nullptr);
    ~gameplay();

private:
    Ui::gameplay *ui;
};

#endif // GAMEPLAY_H
