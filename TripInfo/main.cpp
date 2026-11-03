#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "roadwork.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    RoadWork roadWork;

    engine.rootContext()->setContextProperty(
        "roadWork",
        &roadWork);

    engine.loadFromModule("TripInfo", "Main");

    return app.exec();
}
