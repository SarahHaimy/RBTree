#include "validationsuccess.h"
#include "ui_validationsuccess.h"

ValidationSuccess::ValidationSuccess(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ValidationSuccess)
{
    ui->setupUi(this);
}

ValidationSuccess::~ValidationSuccess()
{
    delete ui;
}
