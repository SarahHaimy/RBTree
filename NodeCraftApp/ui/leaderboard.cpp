#include "ui/leaderboard.h"
#include "ui_leaderboard.h"
#include <algorithm>
#include <QAbstractItemView>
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
    setWindowTitle("NodeCraft — Leaderboard");

    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList() << "Name" << "Score");
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->verticalHeader()->setVisible(false);
    ui->tableWidget->verticalHeader()->setDefaultSectionSize(44);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget->setAlternatingRowColors(true);
    ui->tableWidget->setShowGrid(true);
    ui->tableWidget->setFocusPolicy(Qt::NoFocus);
    ui->tableWidget->setRowCount(0);

    ui->tableWidget->horizontalHeader()->setStyleSheet(
        "QHeaderView::section {"
        "  background-color: #660000;"
        "  color: #FFFFFF;"
        "  font-weight: 700;"
        "  font-size: 16px;"
        "  padding: 12px 16px;"
        "  border: none;"
        "  border-bottom: 2px solid #330000;"
        "}"
    );

    ui->tableWidget->setStyleSheet(
        "QTableWidget {"
        "  background-color: rgba(70, 20, 20, 230);"
        "  alternate-background-color: rgba(92, 26, 26, 225);"
        "  color: #FFFFFF;"
        "  gridline-color: #330000;"
        "  border: 1px solid #660000;"
        "  border-radius: 12px;"
        "  font-size: 15px;"
        "  font-weight: 600;"
        "  selection-background-color: #7A1414;"
        "  selection-color: #FFFFFF;"
        "}"
        "QTableWidget::item {"
        "  padding: 8px 16px;"
        "}"
    );

    ui->backButton->setCursor(Qt::PointingHandCursor);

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
        auto* nameItem = new QTableWidgetItem(QString::fromStdString(players[i].getName()));
        auto* scoreItem = new QTableWidgetItem(QString::number(players[i].getScore()));
        nameItem->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
        scoreItem->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 0, nameItem);
        ui->tableWidget->setItem(i, 1, scoreItem);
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
