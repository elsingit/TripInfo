#include "fetchroadworks.h"

fetchRoadWorks::fetchRoadWorks() {
}

std::map<QString, QString> fetchRoadWorks::roadWorksCall()
{
    QNetworkAccessManager* manager = new QNetworkAccessManager();
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    // Digitraffic-user header
    request.setRawHeader("Digitraffic-User", "TripInfo");

    QNetworkReply *reply = manager->get(request);
}
