#include "roadworks.h"
#include "roadWorkAPI.h"

RoadWorks::RoadWorks(QObject *parent)
    : QObject(parent)
{
}

void RoadWorks::showRoadWorks(bool show)
{
    if (!roadWorkLayerCreated)
    {
        bool isValid = createRoadWorkMap();

        if (isValid)
        {
            roadWorkLayerCreated = true;
        }
    }

    if (roadWorksVisible == show)
        return;

    roadWorksVisible = show;
    emit visibleChanged();

    qDebug() << "Roadworks visible:" << roadWorksVisible;
}

bool RoadWorks::visible() const
{
    return roadWorksVisible;
}

bool RoadWorks::createRoadWorkMap()
{
    roadWorksAPI api;

    auto rawData = api.GetRoadWorks();
    auto roadWorks = api.parseRoadWorks(rawData);

    m_roadWorkList.clear();

    for (const auto&work : roadWorks) {
        m_roadWorkList.append(work.toVariantMap());
    }

    emit roadWorksChanged();

    qDebug() << "Päivitetty: " << api.GetUpdateTime();
    auto testi = roadWorks[0];
    qDebug() << "First:"
             << testi.coordinates.first();
    qDebug() << "Last:"
             << testi.coordinates.last();
    qDebug() << testi.id;
    qDebug() << testi.title;
    qDebug() << testi.desc;
    if (testi.directionDesc != "") {
        qDebug() << testi.directionDesc;
    }
    qDebug() << testi.alertCLocation;
    if (testi.alertCLocationSecond != "") {
        qDebug() << testi.alertCLocationSecond;
    }
    if (!testi.names.isEmpty()) {
        for (auto name : testi.names) {
            qDebug() << name;
        }
    }
    if (!testi.weekday.isEmpty()) {
        for (auto day : testi.weekday) {
            qDebug() << day;
        }
    }
    for (auto start : testi.startTime) {
        qDebug() << start;
    }
    for (auto end : testi.endTime) {
        qDebug() << end;
    }
    for (QString desc : testi.workDesc) {
        qDebug() << desc;
    }


    return true;
}

void RoadWorks::updateRoadWorks()
{
    bool works = createRoadWorkMap();
    if (works) {
        qDebug() << "Updated(:";
    }
}