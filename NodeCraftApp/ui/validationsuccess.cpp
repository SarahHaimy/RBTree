#include "validationsuccess.h"

#include "homepage.h"
#include "leaderboard.h"
#include "gameplay.h"
#include "ui_validationsuccess.h"
#include "uistyle.h"

#include <algorithm>
#include <functional>

ValidationSuccess::ValidationSuccess(GameSession* session, QWidget* parent)
    : QMainWindow(parent),
    ui(new Ui::ValidationSuccess),
    currentSession(session),
    currentNodeDiameter(44)
{
    ui->setupUi(this);
    setWindowTitle("NodeCraft — Puzzle Complete");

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
    ui->nextButton->setCursor(Qt::PointingHandCursor);

    updateScoreUI();
    updateCongratulationsText();
    renderTree();
}

ValidationSuccess::~ValidationSuccess()
{
    clearTreeUI();
    delete ui;
}

/* ---------------- Navigation ---------------- */

void ValidationSuccess::on_homeButton_clicked()
{
    homepage* h = new homepage(currentSession);
    UiStyle::showAppWindow(h);
    close();
}

void ValidationSuccess::on_leaderboardButton_clicked()
{
    Leaderboard* l = new Leaderboard();
    UiStyle::showAppWindow(l);
    close();
}

void ValidationSuccess::on_nextButton_clicked()
{
    if (!currentSession) return;

    Difficulty d = currentSession->getDifficulty();
    currentSession->startRandomPuzzle(d);

    Gameplay* g = new Gameplay(currentSession);
    UiStyle::showAppWindow(g);
    close();
}

/* ---------------- Score ---------------- */

void ValidationSuccess::updateScoreUI()
{
    if (!currentSession) return;

    ui->currentScore->setPlainText(
        "Current Score: " + QString::number(currentSession->getScore())
    );
}

void ValidationSuccess::updateCongratulationsText()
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
        "Congratulations! You have completed this puzzle successfully.\n\n"
        "Points won: +" + QString::number(points)
    );
}

/* ---------------- Tree Rendering ---------------- */

void ValidationSuccess::clearTreeUI()
{
    for (QLabel* lbl : nodeLabels)
        delete lbl;

    nodeLabels.clear();
    nodePositions.clear();
}

void ValidationSuccess::renderTree()
{
    clearTreeUI();

    if (!currentSession || !currentSession->getTree())
        return;

    const RBTree<int>* tree = currentSession->getTree();
    Node<int>* root = tree->getRoot();
    Node<int>* nil  = tree->getNil();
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

void ValidationSuccess::createNodeLabel(int key, Color color, int centerX, int centerY)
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

/* ---------------- Edge Drawing ---------------- */

bool ValidationSuccess::eventFilter(QObject* obj, QEvent* event)
{
    if (obj == ui->treeCanvas && event->type() == QEvent::Resize)
    {
        renderTree();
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
