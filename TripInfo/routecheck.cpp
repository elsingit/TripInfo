#include "routecheck.h"

#include <QLineF>
#include <QPointF>
#include <QtMath>
#include <algorithm>
#include <cmath>

namespace {

// Lat/lon -> local x/y in metres. Accurate enough within one city.
QPointF toMeters(const QGeoCoordinate &c, const QGeoCoordinate &origin)
{
    const double mPerDeg = 111320.0;
    return { (c.longitude() - origin.longitude()) * mPerDeg
                * std::cos(qDegreesToRadians(origin.latitude())),
            (c.latitude() - origin.latitude()) * mPerDeg };
}

double pointToSegment(QPointF p, QPointF a, QPointF b)
{
    const QPointF ab = b - a;
    const double len2 = QPointF::dotProduct(ab, ab);
    const double t = len2 > 0
                         ? std::clamp(QPointF::dotProduct(p - a, ab) / len2, 0.0, 1.0) : 0.0;
    const QPointF d = p - (a + t * ab);
    return std::hypot(d.x(), d.y());
}

double segmentDistance(QPointF a, QPointF b, QPointF c, QPointF d)
{
    if (QLineF(a, b).intersects(QLineF(c, d), nullptr) == QLineF::BoundedIntersection)
        return 0.0;
    return std::min({ pointToSegment(a, c, d), pointToSegment(b, c, d),
                     pointToSegment(c, a, b), pointToSegment(d, a, b) });
}

bool pointInPolygon(QPointF p, const QList<QPointF> &poly)
{
    bool inside = false;
    for (qsizetype i = 0, j = poly.size() - 1; i < poly.size(); j = i++) {
        const QPointF a = poly[i], b = poly[j];
        if ((a.y() > p.y()) != (b.y() > p.y())
            && p.x() < (b.x() - a.x()) * (p.y() - a.y()) / (b.y() - a.y()) + a.x())
            inside = !inside;
    }
    return inside;
}

} // namespace

namespace routecheck {

bool routeHits(const QList<QGeoCoordinate> &route,
               const QList<QGeoCoordinate> &work,
               bool isPolygon, double toleranceM)
{
    if (route.size() < 2 || work.isEmpty())
        return false;

    const QGeoCoordinate origin = route.first();
    QList<QPointF> r, w;
    for (const auto &c : route) r << toMeters(c, origin);
    for (const auto &c : work)  w << toMeters(c, origin);

    if (isPolygon) {
        // Covers a route lying entirely inside the area
        for (const QPointF &p : std::as_const(r))
            if (pointInPolygon(p, w))
                return true;
        if (w.first() != w.last())
            w << w.first();
    }

    const int segments = std::max<int>(1, w.size() - 1);
    for (int i = 0; i + 1 < r.size(); ++i) {
        for (int j = 0; j < segments; ++j) {
            const int next = std::min<int>(j + 1, w.size() - 1);
            if (segmentDistance(r[i], r[i + 1], w[j], w[next]) <= toleranceM)
                return true;
        }
    }
    return false;
}

}