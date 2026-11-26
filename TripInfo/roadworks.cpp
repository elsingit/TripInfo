#include "roadworks.h"
#include "roadWorkAPI.h"
#include "routecheck.h"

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
    m_works.clear();

    for (const auto& work : std::as_const(roadWorks)) {
        m_roadWorkList.append(work.toVariantMap());
        m_works.append(work);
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

int RoadWorks::countRoadWorksOnRoute(const QVariantList &routePath)
{
    QList<QGeoCoordinate> route;
    for (const QVariant &v : routePath)
        route << v.value<QGeoCoordinate>();

    return std::count_if(m_works.cbegin(), m_works.cend(),
                         [&route](const roadWorksAPI::roadWork &item) {
                             return routecheck::routeHits(route, item.coordinates, item.isPolygon);
                         });
}