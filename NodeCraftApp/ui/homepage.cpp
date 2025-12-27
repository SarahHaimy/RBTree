#include "homepage.h"
#include "ui_homepage.h"

homepage::homepage(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::homepage)
{
    ui->setupUi(this);
    // Set icon sizes
    ui->easyButton->setIconSize(QSize(64, 64));
    ui->mediumButton->setIconSize(QSize(64, 64));
    ui->hardButton->setIconSize(QSize(64, 64));

    // Optional: connect signals
    connect(ui->easyButton, &QToolButton::clicked, this, [](){ qDebug() << "Easy clicked!"; });
    connect(ui->mediumButton, &QToolButton::clicked, this, [](){ qDebug() << "Medium clicked!"; });
    connect(ui->hardButton, &QToolButton::clicked, this, [](){ qDebug() << "Hard clicked!"; });

    ui->instructionLabel->setText(
        "1. You will see a Red-Black Tree with some nodes missing or misplaced.\n"
        "2. Insert or move nodes to satisfy Red-Black Tree rules:\n"
        "   - Root must be black\n"
        "   - Red nodes cannot have red children\n"
        "   - All paths from root to leaf must have same number of black nodes\n"
        "3. Select a difficulty: Easy / Medium / Hard\n"
        "4. Click on nodes to move or color them\n"
        "5. Solve the puzzle to complete the tree"
        );

}


homepage::~homepage()
{
    delete ui;
}
