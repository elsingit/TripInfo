#include "roadwork.h"

RoadWork::RoadWork(QObject *parent)
    : QObject(parent)
{
}

void RoadWork::showRoadWorks(bool show)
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

bool RoadWork::visible() const
{
    return roadWorksVisible;
}

bool RoadWork::createRoadWorkMap()
{
    return true;
}