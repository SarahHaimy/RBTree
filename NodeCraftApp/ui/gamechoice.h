#ifndef GAMECHOICE_H
#define GAMECHOICE_H

#include <QMainWindow>

namespace Ui {
class gameChoice;
}

class gameChoice : public QMainWindow
{
    Q_OBJECT

public:
    explicit gameChoice(QWidget *parent = nullptr);
    ~gameChoice();

private:
    Ui::gameChoice *ui;
};

#endif // GAMECHOICE_H
