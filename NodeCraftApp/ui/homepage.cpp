#include "homepage.h"
#include <QDebug>
#include <QPixmap>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QString>
#include <qqmlapplicationengine.h>
#include <QQmlContext>
#include "player.h"
#include "GameSession.h"
#include "gameplay.h"
#include "ui_gameplay.h"

homepage::homepage(GameSession *session, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::homepage),
    currentSession(session)
{
    ui->setupUi(this);

    // ----------------- Set player info -----------------
    ui->nameLabel->setText(QString::fromStdString(currentSession->getPlayer()->getName()));
    ui->idLabel->setText(QString::number(currentSession->getPlayer()->getId()));
    ui->scoreLabel->setText(QString::number(currentSession->getPlayer()->getScore()));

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
    if (!currentSession->getPlayer()) return;

    // 1) Start random puzzle with Easy difficulty
    if (!currentSession->startRandomPuzzle(Difficulty::Easy)) {
        qDebug() << "Failed to start Easy puzzle!";
        delete currentSession;
        return;
    }

    // 2) Create Gameplay window
    Gameplay* gWindow = new Gameplay(currentSession); // pass session if constructor accepts it
    gWindow->show();
    this->hide();
}

void homepage::mediumClicked(bool)
{
    if (!currentSession->getPlayer()) return;


    // 1) Start random puzzle with Easy difficulty
    if (!currentSession->startRandomPuzzle(Difficulty::Medium)) {
        qDebug() << "Failed to start medium puzzle!";
        delete currentSession;
        return;
    }

    // 2) Create Gameplay window
    Gameplay* gWindow = new Gameplay(currentSession); // pass session if constructor accepts it
    gWindow->show();
    this->hide();
}

void homepage::hardClicked(bool)
{
    if (!currentSession->getPlayer()) return;

    // 1) Start random puzzle with Easy difficulty
    if (!currentSession->startRandomPuzzle(Difficulty::Hard)) {
        qDebug() << "Failed to start Easy puzzle!";
        delete currentSession;
        return;
    }

    // 2) Create Gameplay window
    Gameplay* gWindow = new Gameplay(currentSession); // pass session if constructor accepts it
    gWindow->show();
    this->hide();
}
