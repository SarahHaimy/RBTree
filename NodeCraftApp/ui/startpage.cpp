#include "startpage.h"
#include "ui_startpage.h"
#include <QMessageBox>

startPage::startPage(QWidget *parent, Leaderboard* lb)
    : QMainWindow(parent)
    , ui(new Ui::startPage)
    , leaderboard(lb)
{
    ui->setupUi(this);
}

startPage::~startPage()
{
    delete ui;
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
    home->show();


    this->close();  // close startpage
}
