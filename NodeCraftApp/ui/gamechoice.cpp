#include "gamechoice.h"
#include "ui_gamechoice.h"

gameChoice::gameChoice(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::gameChoice)
{
    ui->setupUi(this);
}

gameChoice::~gameChoice()
{
    delete ui;
}
