#ifndef WEATHERAPI_H
#define WEATHERAPI_H

#include <QByteArray>
#include <QList>
#include <QNetworkAccessManager>
#include <QObject>
#include <QStringList>
#include <QXmlStreamReader>

#include "weatherwarnings.h"

struct WeatherResult
{
    QList<weatherwarning> warnings; //relevant warnings found in the feed
    QStringList removedIds; //deals with canceled or updated warnings
    QString error;

    bool ok() const { return error.isEmpty(); }
};

//data access for the FMI feed
//QObject for signal processing
class WeatherAPI : public QObject
{
    Q_OBJECT

public:
    explicit WeatherAPI(QObject *parent = nullptr);

    //asynchronous GET, emits one signal
    void fetch();

    //for parsing and filtering raw feed bytes
    WeatherResult parse(const QByteArray &data) const;

    void setFilters(const QStringList &filters) { filterList = filters; }

signals:
    void warningsFetched(const WeatherResult &result);
    void fetchFailure(const QString &message);

private:
    QStringList parseFeedLinks(const QByteArray &data) const;
    void fetchAlerts(const QStringList &links);
    void parseAlert(QXmlStreamReader &xml, WeatherResult &result) const;
    //isRelevant checks if alert is relevant for Tampere
    bool isRelevant(const weatherwarning &w) const;

    QNetworkAccessManager netam; //HTTP requests
    QStringList filterList;
};

#endif // WEATHERAPI_H
