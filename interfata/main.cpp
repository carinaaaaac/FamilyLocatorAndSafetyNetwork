#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "NetworkManager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    NetworkManager networkManager;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("networkManager", &networkManager);
    engine.loadFromModule("interfata", "Main");
    if (engine.rootObjects().isEmpty())
        return -1;
    return app.exec();
}
