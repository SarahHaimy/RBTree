#include <QApplication>
#include <QFont>
#include "GameSession.h"
#include "ui/startpage.h"
#include "ui/uistyle.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setStyle("Fusion");

    QFont baseFont;
    baseFont.setStyleHint(QFont::SansSerif);
    baseFont.setPixelSize(14);
    a.setFont(baseFont);

    startPage w;
    UiStyle::showAppWindow(&w, false);

    return a.exec();
}
