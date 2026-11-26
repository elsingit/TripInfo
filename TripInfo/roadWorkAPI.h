#ifndef ROADWORKAPI_H
#define ROADWORKAPI_H
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QEventLoop>
#include <QGeoCoordinate>
#include "routecheck.h"
// Fetch data from API
class roadWorksAPI : public QObject
{
    Q_OBJECT
public:
    roadWorksAPI();

    // Url for API call
    QString url = "https://tie.digitraffic.fi/api/traffic-message/v2/roadworks";

    // Struct for storing roadwork information
    struct roadWork {
        QString id;
        QVector<QVector<QGeoCoordinate>> lines;      // one entry per line
        QVector<QGeoCoordinate> coordinates;         // keep flat copy for routeHits / points
        QString title;
        QString desc;
        // Direction description, if exists
        QString directionDesc = "";
        QString alertCLocation;
        // Second location, if both are in Tampere
        QString alertCLocationSecond;
        QVector<QString> names;
        // Weekdays, if told
        QVector<QString> weekday;
        QVector<QString> startTime;
        QVector<QString> endTime;
        QVector<QString> workDesc;
        QString updateTime;
        bool isPolygon = false;

        // Converts the struct into a QVariantMap for QML
        QVariantMap toVariantMap() const {
            QVariantList coords;

            for (const auto& coord : coordinates)
            {
                coords.append(QVariant::fromValue(coord));
            }

            QVariantList lineList;

            for (const auto& line : lines) {
                QVariantList l;
                for (const auto& c : line)
                    l.append(QVariant::fromValue(c));
                lineList.append(QVariant::fromValue(l));
            }

            QVariantList nameList;

            for (const auto& name : names) {
                nameList.append(QVariant::fromValue(name));
            }

            QVariantList days;

            for (const auto& day: weekday) {
                days.append(QVariant::fromValue(day));
            }

            QVariantList start;

            for (const auto& time : startTime) {
                start.append(QVariant::fromValue(time));
            }

            QVariantList end;

            for (const auto& time : endTime) {
                end.append(QVariant::fromValue(time));
            }

            QVariantList work;

            for (const auto& desc : workDesc) {
                work.append(QVariant::fromValue(desc));
            }

            // Connect clocations if there are 2
            QString cLocation = alertCLocation;
            if (alertCLocationSecond != "") {
                cLocation += ", " + alertCLocationSecond;
            }

            return {
                {"id", id}, {"coordinates", coords}, {"lines", lineList}, {"title", title},
                {"desc", desc}, {"directionDesc", directionDesc},
                {"alertCLocation", cLocation},
                {"names", nameList},{"weekday", days}, {"startTime", start},
                {"endTime", end}, {"workDesc", work}, {"updateTime", updateTime}
            };
        }
    };

    // Get all the roadworks
    QByteArray GetRoadWorks();

    // Parse and filter roadworks
    QVector<roadWork> parseRoadWorks(QByteArray &data);
};

#endif // ROADWORKAPI_H
