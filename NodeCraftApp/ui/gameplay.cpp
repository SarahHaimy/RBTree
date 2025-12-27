#include "gameplay.h"
#include "ui_gameplay.h"

gameplay::gameplay(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::gameplay)
{
    ui->setupUi(this);
}

gameplay::~gameplay()
{
    delete ui;
}
