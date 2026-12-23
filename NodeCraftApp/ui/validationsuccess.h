#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QVector>
#include <QMap>
#include <QPoint>
#include <QEvent>
#include <QPainter>

#include "GameSession.h"
#include "RBTree.h"

namespace Ui {
class ValidationSuccess;
}

class ValidationSuccess : public QMainWindow
{
    Q_OBJECT

public:
    explicit ValidationSuccess(GameSession* session, QWidget* parent = nullptr);
    ~ValidationSuccess();

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private slots:
    void on_homeButton_clicked();
    void on_leaderboardButton_clicked();
    void on_nextButton_clicked();

private:
    Ui::ValidationSuccess* ui;
    GameSession* currentSession;

    QVector<QLabel*> nodeLabels;
    QMap<int, QPoint> nodePositions;
    int currentNodeDiameter;

    void updateScoreUI();
    void updateCongratulationsText();
    void renderTree();
    void clearTreeUI();
    void createNodeLabel(int key, Color color, int centerX, int centerY);
};
