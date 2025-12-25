#pragma once

#include <QMainWindow>
#include "EventScheduler.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddEvent();
    void onProcessNext();
    void onRemoveSelected();

private:
    Ui::MainWindow *ui;
    EventScheduler scheduler;

    void refreshTable();
};
