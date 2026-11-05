#include "fetchroadworks.h"

fetchRoadWorks::fetchRoadWorks() {
}

QVector<fetchRoadWorks::RoadWork> fetchRoadWorks::roadworks()
{
    QVector<fetchRoadWorks::RoadWork> roadworks = {};

    QNetworkAccessManager* manager = new QNetworkAccessManager();
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    // Digitraffic-user header
    request.setRawHeader("Digitraffic-User", "TripInfo");

    QNetworkReply *reply = manager->get(request);

    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished,
                     &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError)
    {
        qDebug() << reply->errorString();
        return roadworks;
    }

    QByteArray data = reply->readAll();

    return roadworks;
}
