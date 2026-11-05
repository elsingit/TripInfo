#include "weatherapi.h"

//holds feed URL and poll interval (currently 5 min)
namespace {
    //should this be atom_en-GB.xml instead?
    const QUrl feedUrl("https://alerts.fmi.fi/cap/feed/atom_fi-FI.xml");
    constexpr int timeoutMs = 5 * 60 * 1000;

    QDateTime readDate(QXmlStreamReader &xml)
    {
        return QDateTime::fromString(xml.readElementText(), Qt::ISODate);
    }
}

//constructor
WeatherAPI::WeatherAPI(QObject *parent) : QObject(parent) {}

//fetches feed, calls parse, filters it
void WeatherAPI::fetch() {}

//parses XML document
WeatherResult WeatherAPI::parse() const {}

//parses one alert, adds it to warnings if relevant
void WeatherAPI::parseAlert() const {}

