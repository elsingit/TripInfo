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
    QList<weatherwarnings> warnings; //relevant warnings found in the feed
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
    WeatherResult parse() const;  //ADD PARAMETERS

    void setFilters() {} //ADD PARAMETERS
    QStringList areaFilters() const; // ADD PARAMETERS

signals:
    void warningsFetched(); //ADD PARAMETERS
    void fetchFailure(); //ADD PARAMETERS

private:
    void parseAlert() const; //ADD PARAMETERS

    QNetworkAccessManager netam; //HTTP requests
    QStringList filterList;
};

#endif // WEATHERAPI_H
