#ifndef VALIDATIONFAILED_H
#define VALIDATIONFAILED_H

#include <QMainWindow>
#include <QLabel>
#include <QVector>
#include <QMap>
#include <QPainter>

#include "GameSession.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ValidationFailed; }
QT_END_NAMESPACE

class ValidationFailed : public QMainWindow
{
    Q_OBJECT

public:
    explicit ValidationFailed(GameSession* session, QWidget *parent = nullptr);
    ~ValidationFailed();

protected:
    bool eventFilter(QObject* obj, QEvent* event);

private slots:
    void on_homeButton_clicked();
    void on_leaderboardButton_clicked();
    void on_tryAgainButton_clicked();

private:
    Ui::ValidationFailed *ui;
    GameSession* currentSession;

    // Tree rendering
    QVector<QLabel*> nodeLabels;
    QMap<int, QPoint> nodePositions;

    void updateScoreUI();
    void updateCongratulationsText();
    void renderAttemptTree();
    void clearTreeUI();
    void createNodeLabel(int key, Color color, int x, int y);
};

#endif // VALIDATIONFAILED_H
