#include "roadWorkAPI.h"

fetchRoadWorks::fetchRoadWorks() {
}

QVector<fetchRoadWorks::roadWork> fetchRoadWorks::roadworks()
{
    QVector<fetchRoadWorks::roadWork> roadworks = {};

    QNetworkAccessManager* manager = new QNetworkAccessManager();
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    // Digitraffic-user header
    request.setRawHeader("Digitraffic-User", "TripInfo");

    QNetworkReply *reply = manager->get(request);

    // API call
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished,
                     &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError)
    {
        qDebug() << reply->errorString();
        return roadworks;
    }

    // Received data
    QByteArray data = reply->readAll();

    // Parse data
    QJsonParseError error;
    QJsonDocument doc =
        QJsonDocument::fromJson(data, &error);

    if (error.error != QJsonParseError::NoError)
    {
        qDebug() << error.errorString();
        return roadworks;
    }

    QJsonObject root = doc.object();
    QJsonArray features = root["features"].toArray();

    for (auto feature : features) {
        roadWork item;
        QJsonObject properties =
            feature.toObject()["properties"].toObject();

        item.id = properties["situationId"].toString();

        roadworks.append(item);
    }
    return roadworks;
}
