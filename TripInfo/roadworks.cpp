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

    qDebug() << "Fetched OK, relevant roadworks: " << roadWorks.length();

    return true;
}

void RoadWorks::updateRoadWorks()
{
    bool works = createRoadWorkMap();
    if (works) {
        qDebug() << "Updated(:";
    }
}