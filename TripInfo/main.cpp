#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "roadworks.h"
#include "weatherwarnings.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    RoadWorks roadWorks;
    weatherwarnings weatherWarnings;

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty(
        "roadWorks",
        &roadWorks);
    engine.rootContext()->setContextProperty(
        "weatherWarnings",
        &weatherWarnings);

    roadWorks.showRoadWorks(true);

    engine.loadFromModule("TripInfo", "Main");

    return app.exec();
}
