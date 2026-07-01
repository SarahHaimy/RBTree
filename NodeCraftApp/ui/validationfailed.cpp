#include "validationfailed.h"
#include "ui_validationfailed.h"

#include "homepage.h"
#include "leaderboard.h"
#include "Gameplay.h"
#include <QEvent>

ValidationFailed::ValidationFailed(GameSession* session, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::ValidationFailed),
    currentSession(session)
{
    ui->setupUi(this);
    setFixedSize(1200, 570);

    // Render failed attempt
    ui->centralwidget->installEventFilter(this);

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
        "Sorry! You failed the puzzle. You can try again. "
        "Points won : +" + QString::number(points)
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

    // Left half of screen, compact layout
    int startX = width() / 4;
    int startY = 120;
    int offset = 120;

    std::function<void(Node<int>*, int, int, int)> dfs;
    dfs = [&](Node<int>* node, int x, int y, int off)
    {
        if (node == nil) return;

        createNodeLabel(node->data, node->color, x, y);

        int nextOffset = std::max(30, off / 2);

        dfs(node->leftChild,  x - nextOffset, y + 55, nextOffset);
        dfs(node->rightChild, x + nextOffset, y + 55, nextOffset);
    };

    dfs(root, startX, startY, offset);
    ui->centralwidget->update();
}

void ValidationFailed::createNodeLabel(int key, Color color, int x, int y)
{
    QLabel* lbl = new QLabel(QString::number(key), ui->centralwidget);

    lbl->setAlignment(Qt::AlignCenter);
    lbl->setFixedSize(36, 36);
    lbl->move(x, y);

    nodePositions[key] = QPoint(x + 18, y + 18);

    QString bg = (color == RED) ? "red" : "black";

    lbl->setStyleSheet(
        "QLabel {"
        " border-radius: 18px;"
        " color: white;"
        " background-color: " + bg + ";"
               " font-weight: bold;"
               "}"
        );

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
    if (obj == ui->centralwidget && event->type() == QEvent::Paint)
    {
        if (!currentSession || !currentSession->getTree())
            return false;

        QPainter painter(ui->centralwidget);
        painter.setPen(QPen(Qt::black, 2));

        const RBTree<int>* tree = currentSession->getTree();
        Node<int>* nil = tree->getNil();

        std::function<void(Node<int>*)> drawEdges =
            [&](Node<int>* node)
        {
            if (node == nil) return;
            if (!nodePositions.contains(node->data)) return;

            QPoint p = nodePositions[node->data];

            if (node->leftChild != nil &&
                nodePositions.contains(node->leftChild->data))
            {
                painter.drawLine(p, nodePositions[node->leftChild->data]);
            }

            if (node->rightChild != nil &&
                nodePositions.contains(node->rightChild->data))
            {
                painter.drawLine(p, nodePositions[node->rightChild->data]);
            }

            drawEdges(node->leftChild);
            drawEdges(node->rightChild);
        };

        drawEdges(tree->getRoot());
    }

    return QMainWindow::eventFilter(obj, event);
}


void ValidationFailed::on_homeButton_clicked()
{
    homepage* home = new homepage(currentSession);
    home->show();
    close();
}

void ValidationFailed::on_leaderboardButton_clicked()
{
    Leaderboard* lb = new Leaderboard();
    lb->show();
    close();
}

void ValidationFailed::on_tryAgainButton_clicked()
{
    Gameplay* game = new Gameplay(currentSession);
    game->show();
    close();
}
