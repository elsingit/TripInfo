#ifndef FETCHROADWORKS_H
#define FETCHROADWORKS_H
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QEventLoop>

// Fetch data from API
class fetchRoadWorks
{
public:
    fetchRoadWorks();

    // Url for API call
    QString url = "https://tie.digitraffic.fi/api/traffic-message/v2/roadworks";

    struct RoadWork {
        QString id;
        QVector<double> coordinates;
        QString title;
        QString desc;
        QString roadAccessLocation;
        QString direction;
        QString alertCLocation;
        QVector<QString> names;
        QString weekday = "";
        QDateTime startTime;
        QDateTime endTime;
        QString workDesc;
    };

    // Get all the roadworks
    QVector<RoadWork> roadworks();
};

#endif // FETCHROADWORKS_H
