#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#include <QMainWindow>
#include <QLabel>
#include <QVector>
#include <QMap>
#include <QPoint>
#include <QPainter>
#include "GameSession.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Gameplay; }
QT_END_NAMESPACE

class Gameplay : public QMainWindow
{
    Q_OBJECT

public:
    explicit Gameplay(GameSession* session, QWidget *parent = nullptr);
    ~Gameplay();

private slots:
    void on_homeButton_clicked();
    void on_leaderboardButton_clicked();
    void on_validateButton_clicked();

    void on_LRButton_clicked();
    void on_RRButton_clicked();
    void on_recolorButton_clicked();
    void on_insertLeft_clicked();
    void on_insertRight_clicked();
    int getLeftMostAvailableKey() const;
    void updateNextNodeHint();

private:
    Ui::Gameplay *ui;
    GameSession* currentSession;
    QMap<int, QPoint> nodePositions;

    // -------- Tree UI --------
    QVector<QLabel*> nodeLabels;   // dynamically created labels
    int selectedKey;               // currently selected node key
    int currentNodeDiameter;

    void renderHardMode();
    void renderHardModeTree();
    void renderTree();
    void clearTreeUI();
    void createNodeLabel(int key, Color color, int centerX, int centerY);
    void refreshSelectionStyles();

    void updateScoreUI();

    bool eventFilter(QObject* obj, QEvent* event) override;
};

#endif // GAMEPLAY_H
