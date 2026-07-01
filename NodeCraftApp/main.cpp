#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "GameSession.h"
#include "backend/Backend.h"
#include <QApplication>
#include "ui/startpage.h"


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    startPage w;

    w.show();

    return a.exec();
}
