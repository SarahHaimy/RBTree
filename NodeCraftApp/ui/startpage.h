#ifndef STARTPAGE_H
#define STARTPAGE_H

#include <QMainWindow>

namespace Ui {
class startPage;
}

class startPage : public QMainWindow
{
    Q_OBJECT

public:
    explicit startPage(QWidget *parent = nullptr);
    ~startPage();

private:
    Ui::startPage *ui;
};

#endif // STARTPAGE_H
