#ifndef VALIDATIONSUCCESS_H
#define VALIDATIONSUCCESS_H

#include <QDialog>

namespace Ui {
class ValidationSuccess;
}

class ValidationSuccess : public QDialog
{
    Q_OBJECT

public:
    explicit ValidationSuccess(QWidget *parent = nullptr);
    ~ValidationSuccess();

private:
    Ui::ValidationSuccess *ui;
};

#endif // VALIDATIONSUCCESS_H
