#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "backend/Backend.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    Backend backend;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("backend", &backend);

    // Load firstPage.qml
    engine.load(QUrl(QStringLiteral("qrc:/NodeCraftApp/qml/NodeCraftContent/App.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
