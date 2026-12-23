#include "gameplay.h"
#include "ui/validationfailed.h"
#include "ui_gameplay.h"
#include "uistyle.h"

// include other windows
#include "homepage.h"
#include "leaderboard.h"
#include "validationsuccess.h"

#include <QMouseEvent>
#include <QDebug>
#include <QPainterPath>
#include <algorithm>
#include <functional>

Gameplay::Gameplay(GameSession* session, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::Gameplay),
    currentSession(session),
    selectedKey(-1),
    currentNodeDiameter(52)
{
    ui->setupUi(this);
    setWindowTitle("NodeCraft — Gameplay");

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

    ui->homeButton->setCursor(Qt::PointingHandCursor);
    ui->leaderboardButton->setCursor(Qt::PointingHandCursor);
    ui->LRButton->setCursor(Qt::PointingHandCursor);
    ui->RRButton->setCursor(Qt::PointingHandCursor);
    ui->recolorButton->setCursor(Qt::PointingHandCursor);
    ui->insertLeft->setCursor(Qt::PointingHandCursor);
    ui->insertRight->setCursor(Qt::PointingHandCursor);
    ui->validateButton->setCursor(Qt::PointingHandCursor);

    ui->LRButton->setToolTip("Rotate Left");
    ui->RRButton->setToolTip("Rotate Right");
    ui->recolorButton->setToolTip("Toggle Node Color (Red / Black)");
    ui->validateButton->setToolTip("Validate Red-Black Tree");

    bool hard = currentSession &&
                currentSession->getDifficulty() == Difficulty::Hard;

    ui->insertLeft->setVisible(hard);
    ui->insertRight->setVisible(hard);
    ui->insertLeft->setEnabled(hard);
    ui->insertRight->setEnabled(hard);

    if (hard) {
        ui->currentScore->setFixedHeight(64);
    } else {
        ui->currentScore->setFixedHeight(44);
    }

    updateScoreUI();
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
    UiStyle::showAppWindow(h);
    close();
}

void Gameplay::on_leaderboardButton_clicked()
{
    Leaderboard* l = new Leaderboard();
    UiStyle::showAppWindow(l);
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
        UiStyle::showAppWindow(s);
    }
    else
    {
        qDebug() << "Fail!";
        ValidationFailed* f = new ValidationFailed(currentSession);
        qDebug() << "Created Object";
        UiStyle::showAppWindow(f);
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
    if (!currentSession) return;

    if (currentSession->getDifficulty() == Difficulty::Hard) {
        updateNextNodeHint();
        return;
    }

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

void Gameplay::refreshSelectionStyles()
{
    for (QLabel* lbl : nodeLabels) {
        if (lbl->property("isTreeNode").toBool()) {
            const int key = lbl->property("key").toInt();
            const Color c = static_cast<Color>(lbl->property("nodeColor").toInt());
            lbl->setStyleSheet(UiStyle::nodeStyleSheet(c, key == selectedKey, currentNodeDiameter));
        }
    }
}

bool Gameplay::eventFilter(QObject* obj, QEvent* event)
{
    /* ---------- CANVAS RESIZE ---------- */
    if (obj == ui->treeCanvas && event->type() == QEvent::Resize)
    {
        renderTree();
        return false;
    }

    /* ---------- DRAW TREE EDGES ---------- */
    if (obj == ui->treeCanvas && event->type() == QEvent::Paint)
    {
        if (!currentSession || !currentSession->getTree())
            return false;

        QPainter painter(ui->treeCanvas);
        UiStyle::paintTreeEdges(
            painter,
            currentSession->getTree(),
            nodePositions,
            selectedKey,
            currentNodeDiameter / 2
        );
        return false;
    }

    /* ---------- NODE SELECTION ---------- */
    if (event->type() == QEvent::MouseButtonPress)
    {
        QLabel* lbl = qobject_cast<QLabel*>(obj);
        if (lbl && lbl->property("key").isValid())
        {
            selectedKey = lbl->property("key").toInt();
            refreshSelectionStyles();
            ui->treeCanvas->update();
            return true;
        }
    }

    return QMainWindow::eventFilter(obj, event);
}

void Gameplay::renderHardMode()
{
    const RBTree<int>* tree = currentSession->getTree();
    const PuzzleDef& puzzle = currentSession->getCurrentPuzzle();

    QVector<int> remainingKeys;
    for (int i = 0; i < puzzle.keyCount; ++i) {
        int key = puzzle.keys[i];
        if (!tree->generalContains(tree->getRoot(), key))
            remainingKeys.push_back(key);
    }

    if (remainingKeys.isEmpty())
        return;

    const int canvasW = ui->treeCanvas->width();
    const int chipSize = 40;
    const int gap = 12;
    const int totalW = remainingKeys.size() * chipSize + (remainingKeys.size() - 1) * gap;
    int startX = (canvasW - totalW) / 2;
    const int y = 38;

    QLabel* trayCaption = new QLabel("Remaining Keys (Next Highlighted)", ui->treeCanvas);
    trayCaption->setAlignment(Qt::AlignCenter);
    trayCaption->setStyleSheet(
        "QLabel {"
        "  background: transparent;"
        "  color: #1E3A5F;"
        "  font-size: 12px;"
        "  font-weight: 700;"
        "}"
    );
    trayCaption->setGeometry(0, 12, canvasW, 20);
    trayCaption->show();
    nodeLabels.push_back(trayCaption);

    for (int i = 0; i < remainingKeys.size(); ++i) {
        int key = remainingKeys[i];
        bool isNext = (i == 0);

        QLabel* lbl = new QLabel(QString::number(key), ui->treeCanvas);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setFixedSize(chipSize, chipSize);
        lbl->move(startX, y);
        lbl->setCursor(Qt::PointingHandCursor);
        lbl->setStyleSheet(
            isNext
            ? "QLabel { background-color: #DC2626; color: #FFFFFF; border-radius: 20px; font-weight: 700; font-size: 14px; border: 3px solid #FACC15; }"
            : "QLabel { background-color: #DC2626; color: #FFFFFF; border-radius: 20px; font-weight: 700; font-size: 14px; border: 2px solid #991B1B; }"
        );

        lbl->installEventFilter(this);
        lbl->setProperty("key", key);
        lbl->setProperty("isTreeNode", false);
        lbl->show();
        nodeLabels.push_back(lbl);

        startX += chipSize + gap;
    }
}

void Gameplay::on_insertLeft_clicked()
{
    if (!currentSession) return;

    int keyToInsert = getLeftMostAvailableKey();
    if (keyToInsert == -1) return;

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

    ui->insertLeft->setToolTip("Insert Left — " + text);
    ui->insertRight->setToolTip("Insert Right — " + text);

    ui->currentScore->setPlainText(
        "Current Score: " + QString::number(currentSession->getScore()) +
        "\n" + text
    );

    bool hasNext = (nextKey != -1);
    ui->insertLeft->setEnabled(hasNext);
    ui->insertRight->setEnabled(hasNext);
}

void Gameplay::renderHardModeTree()
{
    const RBTree<int>* tree = currentSession->getTree();
    Node<int>* nil = tree->getNil();
    if (tree->getRoot() == nil)
    {
        int rootKey = currentSession->getCurrentPuzzle().keys[0];
        currentSession->getTree()->createRootManually(rootKey);
        selectedKey = rootKey;
    }

    Node<int>* root = tree->getRoot();
    if (root == nil) return;

    const int canvasW = ui->treeCanvas->width();
    const int canvasH = ui->treeCanvas->height();
    if (canvasW < 100 || canvasH < 100) return;

    const int levels = std::max(1, UiStyle::computeTreeHeight(root, nil));
    currentNodeDiameter = (levels >= 6) ? 42 : 52;

    const int topPad = 104;
    const int bottomPad = 36;
    const int usableH = std::max(80, canvasH - topPad - bottomPad - currentNodeDiameter);
    const int dy = (levels > 1) ? std::clamp(usableH / (levels - 1), 58, 108) : 0;
    const int treeH = (levels - 1) * dy + currentNodeDiameter;
    const int startY = topPad + std::max(0, (canvasH - topPad - bottomPad - treeH) / 2) + currentNodeDiameter / 2;
    const int initOffset = std::clamp(canvasW / 4, 90, 260);

    std::function<void(Node<int>*, int, int, int)> dfs;
    dfs = [&](Node<int>* node, int cx, int cy, int offset)
    {
        if (node == nil) return;

        const int margin = currentNodeDiameter / 2 + 16;
        const int clampedX = std::clamp(cx, margin, canvasW - margin);
        createNodeLabel(node->data, node->color, clampedX, cy);

        const int nextOffset = std::max(44, offset / 2);
        dfs(node->leftChild,  clampedX - offset, cy + dy, nextOffset);
        dfs(node->rightChild, clampedX + offset, cy + dy, nextOffset);
    };

    dfs(root, canvasW / 2, startY, initOffset);
}

void Gameplay::renderTree()
{
    clearTreeUI();
    nodePositions.clear();

    if (!currentSession) return;
    const RBTree<int>* tree = currentSession->getTree();
    if (!tree) return;

    const int canvasW = ui->treeCanvas->width();
    const int canvasH = ui->treeCanvas->height();
    if (canvasW < 100 || canvasH < 100) return;

    if (currentSession->getDifficulty() == Difficulty::Hard)
    {
        renderHardModeTree();
        renderHardMode();
        updateNextNodeHint();
        ui->treeCanvas->update();
        return;
    }

    Node<int>* root = tree->getRoot();
    Node<int>* nil  = tree->getNil();
    if (root == nil) return;

    const int levels = std::max(1, UiStyle::computeTreeHeight(root, nil));
    currentNodeDiameter = (levels >= 6) ? 44 : 52;

    const int topPad = 40;
    const int bottomPad = 40;
    const int usableH = std::max(80, canvasH - topPad - bottomPad - currentNodeDiameter);
    const int dy = (levels > 1) ? std::clamp(usableH / (levels - 1), 64, 114) : 0;
    const int treeH = (levels - 1) * dy + currentNodeDiameter;
    const int startY = topPad + std::max(0, (canvasH - topPad - bottomPad - treeH) / 2) + currentNodeDiameter / 2;
    const int initOffset = std::clamp(canvasW / 4, 100, 270);

    std::function<void(Node<int>*, int, int, int)> dfs;
    dfs = [&](Node<int>* node, int cx, int cy, int offset)
    {
        if (node == nil) return;

        const int margin = currentNodeDiameter / 2 + 16;
        const int clampedX = std::clamp(cx, margin, canvasW - margin);
        createNodeLabel(node->data, node->color, clampedX, cy);

        const int nextOffset = std::max(44, offset / 2);
        dfs(node->leftChild,  clampedX - offset, cy + dy, nextOffset);
        dfs(node->rightChild, clampedX + offset, cy + dy, nextOffset);
    };

    dfs(root, canvasW / 2, startY, initOffset);
    ui->treeCanvas->update();
}

void Gameplay::createNodeLabel(int key, Color color, int centerX, int centerY)
{
    const int radius = currentNodeDiameter / 2;
    nodePositions[key] = QPoint(centerX, centerY);

    QLabel* lbl = new QLabel(QString::number(key), ui->treeCanvas);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setFixedSize(currentNodeDiameter, currentNodeDiameter);
    lbl->move(centerX - radius, centerY - radius);
    lbl->setCursor(Qt::PointingHandCursor);
    lbl->setStyleSheet(UiStyle::nodeStyleSheet(color, key == selectedKey, currentNodeDiameter));

    lbl->installEventFilter(this);
    lbl->setProperty("key", key);
    lbl->setProperty("nodeColor", static_cast<int>(color));
    lbl->setProperty("isTreeNode", true);

    lbl->show();
    nodeLabels.push_back(lbl);
}
