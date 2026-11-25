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

    // Debug print if an error comes up
    if (rawData.isEmpty()) {
        qDebug() << "Roadworks fetch failed";
        return false;
    }

    auto roadWorks = api.parseRoadWorks(rawData);

    // Debug print if an error comes up
    if (roadWorks.isEmpty()) {
        qDebug() << "Roadworks parsing failed";
        return false;
    }

    m_roadWorkList.clear();

    for (const auto& work : roadWorks) {
        m_roadWorkList.append(work.toVariantMap());
    }

    emit roadWorksChanged();

    // Debug print if everything went ok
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