#include "ui/leaderboard.h"
#include "ui_leaderboard.h"
#include <algorithm>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QHeaderView>
#include "RBTree.h"
#include "player.h"

Leaderboard::Leaderboard(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::Leaderboard)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList() << "Name" << "Score");
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->setRowCount(0);


    ui->tableWidget->horizontalHeader()->setStyleSheet(
        "QHeaderView::section {"
        "background-color: #660000;"
        "color: white;"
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

Leaderboard::~Leaderboard()
{
    delete ui;
}

void Leaderboard::addPlayerToLeaderboard(const player& player)
{

    leaderboardTree.insert(player);
    updateLeaderboardDisplay();
    saveLeaderboard();
}

void Leaderboard::updateLeaderboardDisplay()
{
    QVector<player> players;
    leaderboardTree.inOrderTraversal(leaderboardTree.getRoot(), players);
    std::reverse(players.begin(), players.end());

    ui->tableWidget->setRowCount(players.size());

    for (int i = 0; i < players.size(); ++i) {
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(players[i].getName())));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QString::number(players[i].getScore())));
    }
}

void Leaderboard::loadLeaderboard()
{
    QFile file("leaderboard.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    leaderboardTree.clear();

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(",");

        if (parts.size() == 2) {
            leaderboardTree.insert(player(parts[0].toStdString(), parts[1].toInt()));
        }
    }

    file.close();
    updateLeaderboardDisplay();
}

void Leaderboard::saveLeaderboard()
{
    QFile file("leaderboard.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        auto *box = new QMessageBox(QMessageBox::Warning, "Error", "Cannot save leaderboard!", QMessageBox::Ok, this);
        box->setAttribute(Qt::WA_DeleteOnClose);
        box->open();
        return;
    }

    QTextStream out(&file);
    QVector<player> players;
    leaderboardTree.inOrderTraversal(leaderboardTree.getRoot(), players);

    for (const player& p : players) {
        out << QString::fromStdString(p.getName()) << "," << p.getScore() << "\n";
    }

    file.close();
}

