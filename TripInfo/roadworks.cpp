#include "roadworks.h"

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
    fetchRoadWorks api;

    auto roadworks = api.roadworks();

    for (const auto& rw : roadworks)
    {
        qDebug() << rw.id;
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