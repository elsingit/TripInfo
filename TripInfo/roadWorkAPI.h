#ifndef ROADWORKAPI_H
#define ROADWORKAPI_H
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QEventLoop>
#include <QGeoCoordinate>

// Fetch data from API
class fetchRoadWorks
{
public:
    fetchRoadWorks();

    // Url for API call
    QString url = "https://tie.digitraffic.fi/api/traffic-message/v2/roadworks";

    struct roadWork {
        QString id;
        QVector<QGeoCoordinate> coordinates;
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
    };

    // Get all the roadworks
    QVector<roadWork> roadworks();

};

#endif // ROADWORKAPI_H
