#ifndef ROUTECHECK_H
#define ROUTECHECK_H
#include <QGeoCoordinate>
#include <QList>

namespace routecheck {

bool routeHits(const QList<QGeoCoordinate> &route,
               const QList<QGeoCoordinate> &work,
               bool isPolygon, double toleranceM = 15.0);

}

#endif // ROUTECHECK_H
