#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <algorithm>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include "RBTree.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList() << "Name" << "Score");
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->setRowCount(0);
    // Make table headers white with bold font
    ui->tableWidget->horizontalHeader()->setStyleSheet(
        "QHeaderView::section {"
        "background-color: #660000;"  // dark red background for header
        "color: white;"               // white text
        "font-weight: bold;"
        "font-size: 14pt;"
        "border: 1px solid #330000;"
        "}"
        );
    ui->tableWidget->setStyleSheet(
        "QTableWidget {"
        "background-color: rgba(70,20,20,230);"
        "color: white;"
        "gridline-color: #330000;"
        "}"
        );
    loadLeaderboard();
}
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::addPlayerToLeaderboard(const Player& p1)
{

    leaderboard.insert(p1);

    updateLeaderboardDisplay();
    saveLeaderboard();
}

void MainWindow::updateLeaderboardDisplay()
{
    ui->tableWidget->setRowCount(leaderboard.size());
    for (int i = 0; i < leaderboard.size(); ++i) {
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(leaderboard[i].name));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QString::number(leaderboard[i].score)));
    }
}

void MainWindow::loadLeaderboard()
{
    QFile file("leaderboard.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return; // no file yet

    QTextStream in(&file);
    leaderboard.clear();

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(",");
        if (parts.size() == 2) {
            QString name = parts[0];
            int score = parts[1].toInt();
            leaderboard.append(Player(name, score));
        }
    }

    file.close();
    updateLeaderboardDisplay();
}

void MainWindow::saveLeaderboard()
{
    QFile file("leaderboard.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot save leaderboard!");
        return;
    }

    QTextStream out(&file);
    for (const Player &p : leaderboard) {
        out << p.name << "," << p.score << "\n";
    }

    file.close();
}
