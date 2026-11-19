#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "roadworks.h"
#include "roadWorkAPI.h"
#include "weatherwarnings.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    RoadWorks roadWorks;
    roadWorks.showRoadWorks(true);
    weatherwarnings weatherWarnings;

    engine.rootContext()->setContextProperty(
        "roadWorks",
        &roadWorks);
    engine.rootContext()->setContextProperty(
        "weatherWarnings",
        &weatherWarnings);

    engine.loadFromModule("TripInfo", "Main");

    return app.exec();
}
