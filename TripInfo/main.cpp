#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "roadworks.h"
#include "fetchroadworks.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    RoadWorks roadWorks;

    engine.rootContext()->setContextProperty(
        "roadWorks",
        &roadWorks);

    engine.loadFromModule("TripInfo", "Main");

    return app.exec();
}
