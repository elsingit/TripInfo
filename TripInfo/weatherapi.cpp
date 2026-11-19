#include "weatherapi.h"

#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>

//holds feed URL, request timeout
namespace {
    const QUrl feedUrl("https://alerts.fmi.fi/cap/feed/atom_fi-FI.xml");
    //how long to wait for a HTTP request
    constexpr int timeoutMs = 15 * 1000;

    QDateTime readDate(QXmlStreamReader &xml)
    {
        return QDateTime::fromString(xml.readElementText(), Qt::ISODate);
    }
}

//constructor
WeatherAPI::WeatherAPI(QObject *parent) : QObject(parent),
    filterList{"tampere", "pirkanmaa", "koko suomi", "länsi-suomi"}
{
}

//fetches feed, calls parse
void WeatherAPI::fetch() {
    QNetworkRequest req(feedUrl);
    req.setTransferTimeout(timeoutMs);

    QNetworkReply *reply = netam.get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            emit fetchFailure(reply->errorString());
            return;
        }
        emit warningsFetched(parse(reply->readAll()));
    });
}

//handles every alert found in the XML document
WeatherResult WeatherAPI::parse(const QByteArray &data) const
{
    WeatherResult result;
    QXmlStreamReader xml(data);

    while (!xml.atEnd()) {
        xml.readNext();
        if (xml.isStartElement() && xml.name() == u"alert")
            parseAlert(xml, result);
    }

    if (xml.hasError())
        result.error = "XML parse error: " + xml.errorString();

    //remove cancelled or replaced warnings
    result.warnings.removeIf([&](const weatherwarning &w) {
        return result.removedIds.contains(w.id);
    });

    return result;
}

//parses one alert, adds it to warnings if relevant
void WeatherAPI::parseAlert(QXmlStreamReader &xml, WeatherResult &result) const
{
    QString identifier, msgType, status, references;
    QDateTime sent;
    weatherwarning w;
    bool infoSeen = false;

    //every child is read or skipped or reader gets out of sync
    while (xml.readNextStartElement()) {
        const auto name = xml.name();

        if (name == u"identifier")      identifier = xml.readElementText();
        else if (name == u"msgType")    msgType = xml.readElementText(); //alert/update/cancel or none of those
        else if (name == u"status")     status = xml.readElementText(); //is it a "real" alert
        else if (name == u"references") references = xml.readElementText(); //what is updated/canceled
        else if (name == u"sent")       sent = readDate(xml);
        else if (name == u"info" && !infoSeen) {
            infoSeen = true;
            while (xml.readNextStartElement()) {
                const auto n = xml.name();
                if (n == u"event")            w.event = xml.readElementText();
                else if (n == u"severity")    w.severity = xml.readElementText();
                else if (n == u"urgency")     w.urgency = xml.readElementText();
                else if (n == u"certainty")   w.certainty = xml.readElementText();
                else if (n == u"headline")    w.headline = xml.readElementText();
                else if (n == u"description") w.description = xml.readElementText();
                else if (n == u"instruction") w.instruction = xml.readElementText();
                else if (n == u"onset")       w.onset = readDate(xml);
                else if (n == u"expires")     w.expires = readDate(xml);
                else if (n == u"area") {
                    while (xml.readNextStartElement()) {
                        if (xml.name() == u"areaDesc")
                            w.areas << xml.readElementText();
                        else
                            xml.skipCurrentElement();
                    }
                } else {
                    xml.skipCurrentElement();
                }
            }
        } else {
            xml.skipCurrentElement();
        }
    }

    //ignores alerts that are tests etc
    if (status != u"Actual")
        return;

    //<references> is "sender,identifier,sent sender,identifier,sent ..."
    //both update and cancel refer to earlier alerts that should disappear
    if (msgType == u"Update" || msgType == u"Cancel") {
        for (const QString &ref : references.split(' ', Qt::SkipEmptyParts)) {
            const QStringList parts = ref.split(',');
            if (parts.size() < 2)
                continue;
            const QString oldId = parts.at(1);
            result.removedIds << oldId;
            result.warnings.removeIf(
                [&oldId](const weatherwarning &x) { return x.id == oldId; });
        }
    }

    if (msgType == u"Cancel")
        return;

    w.id = identifier;
    w.sent = sent;

    if (isRelevant(w))
        result.warnings.append(w);
}

bool WeatherAPI::isRelevant(const weatherwarning &w) const
{
    for (const QString &area : w.areas) {
        const QString a = area.toLower();
        for (const QString &filter : filterList)
            if (a.contains(filter))
                return true;
    }
    return false;
}