#include "Gameplay.h"
#include "ui/validationfailed.h"
#include "ui_Gameplay.h"

// include other windows
#include "homepage.h"
#include "leaderboard.h"
#include "validationsuccess.h"
//#include "validationfail.h"

#include <QMouseEvent>
#include <QDebug>
#include <QPainterPath>

Gameplay::Gameplay(GameSession* session, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::Gameplay),
    currentSession(session),
    selectedKey(-1)
{
    ui->setupUi(this);
    ui->centralwidget->installEventFilter(this);
    this->setFixedSize(1200, 570);

    bool hard = currentSession &&
                currentSession->getDifficulty() == Difficulty::Hard;

    ui->insertLeft->setVisible(hard);
    ui->insertRight->setVisible(hard);
    ui->insertLeft->setEnabled(hard);
    ui->insertRight->setEnabled(hard);

    updateScoreUI();
    if (hard)
    {
        const PuzzleDef& puzzle = currentSession->getCurrentPuzzle();
        const RBTree<int>* tree = currentSession->getTree();
    }
    renderTree();
}

Gameplay::~Gameplay()
{
    clearTreeUI();
    delete ui;
}

/* ---------------- Navigation ---------------- */

void Gameplay::on_homeButton_clicked()
{
    homepage* h = new homepage(currentSession);
    h->show();
    close();
}

void Gameplay::on_leaderboardButton_clicked()
{
    Leaderboard* l = new Leaderboard();
    l->show();
    close();
}

/* ---------------- Validation ---------------- */

void Gameplay::on_validateButton_clicked()
{
    if (!currentSession) return;

    if (currentSession->tryFinish())
    {
        qDebug() << "Success!";
        ValidationSuccess* s = new ValidationSuccess(currentSession);
        s->show();
    }
    else
    {
        qDebug() << "Fail!";
        ValidationFailed* f = new ValidationFailed(currentSession);
        qDebug() << "Created Object";
        f->show();
    }
    close();
}

/* ---------------- Tree Actions ---------------- */

void Gameplay::on_LRButton_clicked()
{
    if (selectedKey == -1) return;

    if (currentSession->rotateLeft(selectedKey))
    {
        renderTree();
        updateScoreUI();
    }
}

void Gameplay::on_RRButton_clicked()
{
    if (selectedKey == -1) return;

    if (currentSession->rotateRight(selectedKey))
    {
        renderTree();
        updateScoreUI();
    }
}

void Gameplay::on_recolorButton_clicked()
{
    if (selectedKey == -1) return;

    // toggle color
    Node<int>* node = currentSession->getTree()->findNodeByKeyAnywhere(selectedKey);
    if (!node) return;

    if (node->color == RED)
        currentSession->recolorBlack(selectedKey);
    else
        currentSession->recolorRed(selectedKey);

    renderTree();
    updateScoreUI();
    updateNextNodeHint();
}

/* ---------------- Score ---------------- */

void Gameplay::updateScoreUI()
{
    ui->currentScore->setPlainText(
        "Current Score: " + QString::number(currentSession->getScore())
        );
}

/* ---------------- Tree Rendering ---------------- */

void Gameplay::clearTreeUI()
{
    for (QLabel* lbl : nodeLabels)
        delete lbl;

    nodeLabels.clear();
}

bool Gameplay::eventFilter(QObject* obj, QEvent* event)
{
    /* ---------- DRAW TREE EDGES ---------- */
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

            QPoint parentPos = nodePositions[node->data];

            if (node->leftChild != nil &&
                nodePositions.contains(node->leftChild->data))
            {
                painter.drawLine(parentPos,
                                 nodePositions[node->leftChild->data]);
            }

            if (node->rightChild != nil &&
                nodePositions.contains(node->rightChild->data))
            {
                painter.drawLine(parentPos,
                                 nodePositions[node->rightChild->data]);
            }

            drawEdges(node->leftChild);
            drawEdges(node->rightChild);
        };

        drawEdges(tree->getRoot());

        // ---------- DRAW SELECTION ARROW ----------
        if (selectedKey != -1 && nodePositions.contains(selectedKey))
        {
            QPoint center = nodePositions[selectedKey];

            QPainterPath arrow;
            arrow.moveTo(center.x() - 45, center.y());
            arrow.lineTo(center.x() - 30, center.y() - 10);
            arrow.lineTo(center.x() - 30, center.y() + 10);
            arrow.closeSubpath();

            painter.setBrush(QColor(160, 64, 255)); // purple
            painter.setPen(Qt::NoPen);
            painter.drawPath(arrow);
        }
        return false; // allow normal painting
    }


    /* ---------- NODE SELECTION ---------- */
    if (event->type() == QEvent::MouseButtonPress)
    {
        QLabel* lbl = qobject_cast<QLabel*>(obj);
        if (lbl)
        {
            selectedKey = lbl->property("key").toInt();

            for (QLabel* l : nodeLabels)
                l->setStyleSheet(
                    l->styleSheet().replace("border: 3px solid yellow;", "")
                    );

            lbl->setStyleSheet(lbl->styleSheet() +
                               "border: 3px solid yellow;");
            ui->centralwidget->update();
            return true;
        }
    }

    return QMainWindow::eventFilter(obj, event);
}


void Gameplay::renderHardMode()
{
    const RBTree<int>* tree = currentSession->getTree();
    Node<int>* root = tree->getRoot();
    Node<int>* nil  = tree->getNil();

    int centerX = width() / 2;
    int rootY   = 200;

    // Draw available keys row
    const PuzzleDef& puzzle = currentSession->getCurrentPuzzle();

    int counter = 0;
    for (int i = 0; i < puzzle.keyCount; ++i)
    {
        int key = puzzle.keys[i];
        if (tree->generalContains(tree->getRoot(), key)) counter++;
    }

    int startX = centerX - 25*(puzzle.keyCount-counter);
    int y = 60;

    for (int i = 0; i < puzzle.keyCount; ++i)
    {
        int key = puzzle.keys[i];

        if (tree->generalContains(tree->getRoot(), key))
            continue; // already inserted

        QLabel* lbl = new QLabel(QString::number(key), this);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setFixedSize(40, 40);
        lbl->move(startX, y);
        lbl->setStyleSheet(
            "QLabel { background: red; color: white; border-radius: 20px; }"
            );

        lbl->installEventFilter(this);
        lbl->setProperty("key", key);
        lbl->show();
        nodeLabels.push_back(lbl);

        startX += 50;
    }
}

void Gameplay::on_insertLeft_clicked()
{
    if (!currentSession) return;

    int keyToInsert = getLeftMostAvailableKey();
    if (keyToInsert == -1) return;

    RBTree<int>* tree = currentSession->getTree();

    currentSession->insertLeft(selectedKey, keyToInsert);
    selectedKey = keyToInsert;

    renderTree();
    updateNextNodeHint();
}


void Gameplay::on_insertRight_clicked()
{
    if (!currentSession) return;

    int keyToInsert = getLeftMostAvailableKey();
    if (keyToInsert == -1) return;

    RBTree<int>* tree = currentSession->getTree();

    currentSession->insertRight(selectedKey, keyToInsert);
    selectedKey = keyToInsert;
    renderTree();
    updateNextNodeHint();
}


int Gameplay::getLeftMostAvailableKey() const
{
    const PuzzleDef& puzzle = currentSession->getCurrentPuzzle();
    const RBTree<int>* tree = currentSession->getTree();

    for (int i = 0; i < puzzle.keyCount; ++i)
    {
        if (!tree->generalContains(tree->getRoot(), puzzle.keys[i]))
            return puzzle.keys[i];
    }
    return -1;
}

void Gameplay::updateNextNodeHint()
{
    if (!currentSession ||
        currentSession->getDifficulty() != Difficulty::Hard)
        return;

    int nextKey = getLeftMostAvailableKey();

    QString text;
    if (nextKey == -1)
        text = "All nodes inserted";
    else
        text = "Next node: " + QString::number(nextKey);

    // Tooltip on buttons
    ui->insertLeft->setToolTip(text);
    ui->insertRight->setToolTip(text);

    // Optional: also show in score box (recommended)
    ui->currentScore->setPlainText(
        "Current Score: " + QString::number(currentSession->getScore()) +
        "\n" + text
        );

    bool hasNext = (nextKey != -1);
    ui->insertLeft->setEnabled(hasNext);
    ui->insertRight->setEnabled(hasNext);
}



void Gameplay::renderHardModeTree(){
    const RBTree<int>* tree = currentSession->getTree();
    Node<int>* nil  = tree->getNil();
    if (tree->getRoot() == nil)
    {
        int rootKey = currentSession->getCurrentPuzzle().keys[0];
        currentSession->getTree()->createRootManually(rootKey);
        selectedKey = rootKey;
    }

    Node<int>* root = tree->getRoot();
    if (root == nil) return;

    std::function<void(Node<int>*, int, int, int)> dfs;
    dfs = [&](Node<int>* node, int x, int y, int offset)
    {
        if (node == nil) return;

        createNodeLabel(node->data, node->color, x, y);

        dfs(node->leftChild,  x - offset * 1.2, y + 50, std::max(40, offset / 2));
        dfs(node->rightChild, x + offset * 1.2, y + 50, std::max(40, offset / 2));
    };

    dfs(root, width() / 2, 180, 160);
}


void Gameplay::renderTree()
{
    clearTreeUI();
    nodePositions.clear();

    const RBTree<int>* tree = currentSession->getTree();
    if (!tree) return;

    if (currentSession->getDifficulty() == Difficulty::Hard)
    {
        renderHardModeTree();
        renderHardMode();
        updateNextNodeHint();
        ui->centralwidget->update();
        return;
    }

    Node<int>* root = tree->getRoot();
    Node<int>* nil  = tree->getNil();

    if (root == nil) return;

    // Simple recursive layout
    std::function<void(Node<int>*, int, int, int)> dfs;
    dfs = [&](Node<int>* node, int x, int y, int offset)
    {
        if (node == nil) return;

        createNodeLabel(node->data, node->color, x, y);

        dfs(node->leftChild,  x - offset * 1.2, y + 50, std::max(40, offset / 2));
        dfs(node->rightChild, x + offset * 1.2, y + 50, std::max(40, offset / 2));
    };

    dfs(root, width() / 2, 100, 180);
    update();
    ui->centralwidget->update();
}

void Gameplay::createNodeLabel(int key, Color color, int x, int y)
{
    nodePositions[key] = QPoint(x + 25, y + 25); // center of node

    QLabel* lbl = new QLabel(QString::number(key), this);

    lbl->setAlignment(Qt::AlignCenter);
    lbl->setFixedSize(50, 50);
    lbl->move(x, y);

    QString bg = (color == RED) ? "red" : "black";

    lbl->setStyleSheet(
        "QLabel {"
        " border-radius: 25px;"
        " color: white;"
        " background-color: " + bg + ";"
               " font-weight: bold;"
               "}"
        );

    // click selection
    lbl->installEventFilter(this);
    lbl->setProperty("key", key);

    lbl->show();
    nodeLabels.push_back(lbl);
}
