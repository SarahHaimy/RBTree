#include "startpage.h"
#include "ui_startpage.h"
#include "uistyle.h"
#include <QKeyEvent>
#include <QMessageBox>

startPage::startPage(QWidget *parent, Leaderboard* lb)
    : QMainWindow(parent)
    , ui(new Ui::startPage)
    , leaderboard(lb)
{
    ui->setupUi(this);
    setWindowTitle("NodeCraft");

    ui->nameText->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->nameText->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->nameText->setTabChangesFocus(true);
    ui->nameText->installEventFilter(this);
    ui->nameText->setFocus();

    ui->StartButton->setCursor(Qt::PointingHandCursor);
}

startPage::~startPage()
{
    delete ui;
}

bool startPage::eventFilter(QObject* obj, QEvent* event)
{
    if (obj == ui->nameText && event->type() == QEvent::KeyPress) {
        auto* keyEvent = static_cast<QKeyEvent*>(event);
        if (keyEvent->key() == Qt::Key_Return || keyEvent->key() == Qt::Key_Enter) {
            on_StartButton_clicked();
            return true;
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void startPage::on_StartButton_clicked()
{
    QString playerName = ui->nameText->toPlainText().trimmed();

    if (playerName.isEmpty()) {
        auto *box = new QMessageBox(QMessageBox::Warning, "Input Error", "Please enter your name!", QMessageBox::Ok, this);
        box->setAttribute(Qt::WA_DeleteOnClose);
        box->open();
        return;
    }

    // 1. Create player object
    player* newPlayer = new player(playerName.toStdString());

    // 2. Add to leaderboard
    if (leaderboard) {
        leaderboard->addPlayerToLeaderboard(*newPlayer);
    }

    // 3. Switch to homepage
    GameSession* session = new GameSession();
    session->setPlayer(newPlayer);

    homepage* home = new homepage(session);
    UiStyle::showAppWindow(home);

    this->close();  // close startpage
}
