#include "startpage.h"
#include "ui_startpage.h"

startPage::startPage(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::startPage)
{
    ui->setupUi(this);
}

startPage::~startPage()
{
    delete ui;
}
