#include "homepage.h"
#include <QDebug>
#include <QPixmap>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QString>
#include "player.h"

homepage::homepage(player* p, QWidget *parent)
    : QWidget(parent),
    ui(new Ui::homepage),
    currentPlayer(p)
{
    ui->setupUi(this);

    // ----------------- Set player info -----------------
    ui->nameLabel->setText(QString::fromStdString(currentPlayer->getName()));
    ui->idLabel->setText(QString::number(currentPlayer->getId()));
    ui->scoreLabel->setText(QString::number(currentPlayer->getScore()));

    // ----------------- Set difficulty icons -----------------
    ui->easyLabel->setPixmap(QPixmap(":/images/easy.png").scaled(64,64,Qt::KeepAspectRatio));
    ui->mediumLabel->setPixmap(QPixmap(":/images/medium.png").scaled(64,64,Qt::KeepAspectRatio));
    ui->hardLabel->setPixmap(QPixmap(":/images/hard.png").scaled(64,64,Qt::KeepAspectRatio));

    // ----------------- Set instructions -----------------
    QStringList instructions = {
        "• Fix the red-black tree to satisfy all rules.",
        "• Each node is either red or black.",
        "• Root must always be black.",
        "• Red nodes cannot have red children.",
        "• Every path from root to NULL has the same number of black nodes.",
        "• Click on nodes to select them.",
        "• Apply rotations or recoloring when needed.",
        "• Choose the correct operation carefully.",
        "• Earn points for each correct solution."
    };

    ui->ruleLabel1->setText(instructions[0]);
    ui->ruleLabel2->setText(instructions[1]);
    ui->ruleLabel3->setText(instructions[2]);
    ui->ruleLabel4->setText(instructions[3]);
    ui->ruleLabel5->setText(instructions[4]);
    ui->ruleLabel6->setText(instructions[5]);
    ui->ruleLabel7->setText(instructions[6]);
    ui->ruleLabel8->setText(instructions[7]);
    ui->ruleLabel9->setText(instructions[8]);

    // Enable word wrap for longer labels
    ui->ruleLabel5->setWordWrap(true);
    ui->ruleLabel8->setWordWrap(true);
    ui->ruleLabel9->setWordWrap(true);

    // ----------------- Connect difficulty buttons -----------------
    connect(ui->easyButton, &QPushButton::clicked, this, &homepage::easyClicked);
    connect(ui->mediumButton, &QPushButton::clicked, this, &homepage::mediumClicked);
    connect(ui->hardButton, &QPushButton::clicked, this, &homepage::hardClicked);
}

homepage::~homepage()
{
    delete ui;
}

// ----------------- Slots -----------------
void homepage::easyClicked(bool)
{
    currentPlayer->addScore(Difficulty::Easy);
    ui->scoreLabel->setText(QString::number(currentPlayer->getScore()));
    qDebug() << "Easy clicked. Score:" << currentPlayer->getScore();
}

void homepage::mediumClicked(bool)
{
    currentPlayer->addScore(Difficulty::Medium);
    ui->scoreLabel->setText(QString::number(currentPlayer->getScore()));
    qDebug() << "Medium clicked. Score:" << currentPlayer->getScore();
}

void homepage::hardClicked(bool)
{
    currentPlayer->addScore(Difficulty::Hard);
    ui->scoreLabel->setText(QString::number(currentPlayer->getScore()));
    qDebug() << "Hard clicked. Score:" << currentPlayer->getScore();
}
