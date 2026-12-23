#include "homepage.h"
#include <QDebug>
#include <QPixmap>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QString>
#include "player.h"
#include "GameSession.h"
#include "gameplay.h"
#include "uistyle.h"

homepage::homepage(GameSession *session, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::homepage),
    currentSession(session)
{
    ui->setupUi(this);
    setWindowTitle("NodeCraft — Home");

    // ----------------- Set player info -----------------
    if (currentSession && currentSession->getPlayer()) {
        ui->nameLabel->setText("Player: " + QString::fromStdString(currentSession->getPlayer()->getName()));
        ui->idLabel->setText("ID: #" + QString::number(currentSession->getPlayer()->getId()));
        ui->scoreLabel->setText("Score: " + QString::number(currentSession->getPlayer()->getScore()));
    }

    // ----------------- Set difficulty icons -----------------
    ui->easyLabel->setPixmap(QPixmap(":/images/easy.png").scaled(112, 68, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    ui->mediumLabel->setPixmap(QPixmap(":/images/medium.png").scaled(112, 68, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    ui->hardLabel->setPixmap(QPixmap(":/images/hard.png").scaled(112, 68, Qt::KeepAspectRatio, Qt::SmoothTransformation));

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

    QLabel* ruleLabels[] = {
        ui->ruleLabel1, ui->ruleLabel2, ui->ruleLabel3,
        ui->ruleLabel4, ui->ruleLabel5, ui->ruleLabel6,
        ui->ruleLabel7, ui->ruleLabel8, ui->ruleLabel9
    };

    for (int i = 0; i < 9; ++i) {
        ruleLabels[i]->setText(instructions[i]);
        ruleLabels[i]->setWordWrap(true);
    }

    ui->easyButton->setCursor(Qt::PointingHandCursor);
    ui->mediumButton->setCursor(Qt::PointingHandCursor);
    ui->hardButton->setCursor(Qt::PointingHandCursor);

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

    if (!currentSession->startRandomPuzzle(Difficulty::Easy)) {
        qDebug() << "Failed to start Easy puzzle!";
        delete currentSession;
        return;
    }

    Gameplay* gWindow = new Gameplay(currentSession);
    UiStyle::showAppWindow(gWindow);
    this->close();
}

void homepage::mediumClicked(bool)
{
    if (!currentSession->getPlayer()) return;

    if (!currentSession->startRandomPuzzle(Difficulty::Medium)) {
        qDebug() << "Failed to start medium puzzle!";
        delete currentSession;
        return;
    }

    Gameplay* gWindow = new Gameplay(currentSession);
    UiStyle::showAppWindow(gWindow);
    this->close();
}

void homepage::hardClicked(bool)
{
    if (!currentSession->getPlayer()) return;

    if (!currentSession->startRandomPuzzle(Difficulty::Hard)) {
        qDebug() << "Failed to start Hard puzzle!";
        delete currentSession;
        return;
    }

    Gameplay* gWindow = new Gameplay(currentSession);
    UiStyle::showAppWindow(gWindow);
    this->close();
}
