#include "Leaderboard.h"
#include "./ui_Leaderboard.h"
#include <algorithm>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include "RBTree.h"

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
    p.addScore(difficulty);
    leaderboardTree.insertNode(player); 
    updateLeaderboardDisplay();
    saveLeaderboard();
}

void Leaderboard::updateLeaderboardDisplay()
{
    QVector<Player> players = leaderboardTree.inOrderTraversal(); 
    std::reverse(players.begin(), players.end()); 

    ui->tableWidget->setRowCount(players.size());

    for (int i = 0; i < players.size(); ++i) {
        ui->tableWidget->setItem(i, 0,
            new QTableWidgetItem(players[i].name));
        ui->tableWidget->setItem(i, 1,
            new QTableWidgetItem(QString::number(players[i].score)));
    }
}

void Leaderboard::loadLeaderboard()
{
    QFile file("leaderboard.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return; 

    QTextStream in(&file);
    leaderboardTree.clearTree();  

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(",");

        if (parts.size() == 2) {
            leaderboardTree.insertNode(Player(parts[0], parts[1].toInt()));
        }
    }

    file.close();
    updateLeaderboardDisplay();
}

void Leaderboard::saveLeaderboard()
{
    QFile file("leaderboard.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot save leaderboard!");
        return;
    }

    QTextStream out(&file);
    QVector<player> players = leaderboardTree.inOrderTraversal();

    for (const player& p : players) {
        out << p.name << "," << p.score << "\n";
    }

    file.close();
}

