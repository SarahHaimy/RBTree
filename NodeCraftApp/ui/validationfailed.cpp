#include "validationfailed.h"
#include "ui_validationfailed.h"

#include "homepage.h"
#include "leaderboard.h"
#include "gameplay.h"
#include "uistyle.h"
#include <QEvent>
#include <algorithm>
#include <functional>

ValidationFailed::ValidationFailed(GameSession* session, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::ValidationFailed),
    currentSession(session),
    currentNodeDiameter(44)
{
    ui->setupUi(this);
    setWindowTitle("NodeCraft — Try Again");

    ui->treeCanvas->installEventFilter(this);

    ui->homeButton->setStyleSheet(UiStyle::navButtonStyle());
    ui->leaderboardButton->setStyleSheet(UiStyle::navButtonStyle());
    ui->currentScore->setStyleSheet(UiStyle::scoreHudStyle());
    ui->treeCanvas->setStyleSheet(UiStyle::canvasFrameStyle());

    ui->currentScore->setReadOnly(true);
    ui->currentScore->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->currentScore->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->currentScore->setTextInteractionFlags(Qt::NoTextInteraction);
    {
        QTextOption opt = ui->currentScore->document()->defaultTextOption();
        opt.setAlignment(Qt::AlignCenter);
        ui->currentScore->document()->setDefaultTextOption(opt);
    }

    ui->plainTextEdit->setReadOnly(true);
    ui->plainTextEdit->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->plainTextEdit->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->plainTextEdit->setTextInteractionFlags(Qt::NoTextInteraction);

    ui->homeButton->setCursor(Qt::PointingHandCursor);
    ui->leaderboardButton->setCursor(Qt::PointingHandCursor);
    ui->tryAgainButton->setCursor(Qt::PointingHandCursor);

    updateScoreUI();
    updateCongratulationsText();
    renderAttemptTree();
}

ValidationFailed::~ValidationFailed()
{
    clearTreeUI();
    delete ui;
}

void ValidationFailed::updateScoreUI()
{
    if (!currentSession) return;

    ui->currentScore->setPlainText(
        "Current Score: " + QString::number(currentSession->getScore())
    );
}

void ValidationFailed::updateCongratulationsText()
{
    if (!currentSession) return;

    int points = 0;
    Difficulty d = currentSession->getDifficulty();

    switch (d)
    {
    case Difficulty::Easy:   points = 1; break;
    case Difficulty::Medium: points = 2; break;
    case Difficulty::Hard:   points = 3; break;
    default:     points = 0; break;
    }

    ui->plainTextEdit->setPlainText(
        "Sorry! You failed the puzzle. You can try again.\n\n"
        "Points won: +" + QString::number(points)
    );
}

void ValidationFailed::renderAttemptTree()
{
    clearTreeUI();

    if (!currentSession || !currentSession->getTree())
        return;

    RBTree<int>* tree = currentSession->getTree();
    Node<int>* root = tree->getRoot();
    Node<int>* nil = tree->getNil();
    if (root == nil) return;

    const int canvasW = ui->treeCanvas->width();
    const int canvasH = ui->treeCanvas->height();
    if (canvasW < 100 || canvasH < 100) return;

    const int levels = std::max(1, UiStyle::computeTreeHeight(root, nil));
    currentNodeDiameter = (levels >= 6) ? 38 : 46;

    const int topPad = 36;
    const int bottomPad = 36;
    const int usableH = std::max(80, canvasH - topPad - bottomPad - currentNodeDiameter);
    const int dy = (levels > 1) ? std::clamp(usableH / (levels - 1), 56, 100) : 0;
    const int treeH = (levels - 1) * dy + currentNodeDiameter;
    const int startY = topPad + std::max(0, (canvasH - topPad - bottomPad - treeH) / 2) + currentNodeDiameter / 2;
    const int initOffset = std::clamp(canvasW / 4, 70, 200);

    std::function<void(Node<int>*, int, int, int)> dfs;
    dfs = [&](Node<int>* node, int cx, int cy, int off)
    {
        if (node == nil) return;

        const int margin = currentNodeDiameter / 2 + 14;
        const int clampedX = std::clamp(cx, margin, canvasW - margin);
        createNodeLabel(node->data, node->color, clampedX, cy);

        const int nextOffset = std::max(36, off / 2);
        dfs(node->leftChild,  clampedX - off, cy + dy, nextOffset);
        dfs(node->rightChild, clampedX + off, cy + dy, nextOffset);
    };

    dfs(root, canvasW / 2, startY, initOffset);
    ui->treeCanvas->update();
}

void ValidationFailed::createNodeLabel(int key, Color color, int centerX, int centerY)
{
    const int radius = currentNodeDiameter / 2;
    nodePositions[key] = QPoint(centerX, centerY);

    QLabel* lbl = new QLabel(QString::number(key), ui->treeCanvas);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setFixedSize(currentNodeDiameter, currentNodeDiameter);
    lbl->move(centerX - radius, centerY - radius);
    lbl->setStyleSheet(UiStyle::nodeStyleSheet(color, false, currentNodeDiameter));

    lbl->show();
    nodeLabels.push_back(lbl);
}

void ValidationFailed::clearTreeUI()
{
    for (QLabel* lbl : nodeLabels)
        delete lbl;

    nodeLabels.clear();
    nodePositions.clear();
}

bool ValidationFailed::eventFilter(QObject* obj, QEvent* event)
{
    if (obj == ui->treeCanvas && event->type() == QEvent::Resize)
    {
        renderAttemptTree();
        return false;
    }

    if (obj == ui->treeCanvas && event->type() == QEvent::Paint)
    {
        if (!currentSession || !currentSession->getTree())
            return false;

        QPainter painter(ui->treeCanvas);
        UiStyle::paintTreeEdges(painter, currentSession->getTree(), nodePositions, -1, currentNodeDiameter / 2);
    }

    return QMainWindow::eventFilter(obj, event);
}

void ValidationFailed::on_homeButton_clicked()
{
    homepage* home = new homepage(currentSession);
    UiStyle::showAppWindow(home);
    close();
}

void ValidationFailed::on_leaderboardButton_clicked()
{
    Leaderboard* lb = new Leaderboard();
    UiStyle::showAppWindow(lb);
    close();
}

void ValidationFailed::on_tryAgainButton_clicked()
{
    Gameplay* game = new Gameplay(currentSession);
    UiStyle::showAppWindow(game);
    close();
}
