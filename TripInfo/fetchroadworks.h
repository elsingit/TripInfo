#ifndef FETCHROADWORKS_H
#define FETCHROADWORKS_H
#include <map>
#include <QNetworkAccessManager>
// Fetch data from API
class fetchRoadWorks
{
public:
    fetchRoadWorks();

    // Url for API call
    QString url = "https://tie.digitraffic.fi/api/traffic-message/v2/roadworks";

    std::map<QString, QString> roadWorksCall();
};

#endif // FETCHROADWORKS_H
