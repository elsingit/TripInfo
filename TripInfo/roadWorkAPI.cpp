#include "roadWorkAPI.h"

roadWorksAPI::roadWorksAPI() {
}

QVector<roadWorksAPI::roadWork> roadWorksAPI::parseRoadWorks(QByteArray &data)
{
    // Vector for storing all the roadworks
    QVector<roadWorksAPI::roadWork> roadworks = {};

    // Parse data
    QJsonParseError error;
    QJsonDocument doc =
        QJsonDocument::fromJson(data, &error);

    // Return empty vector if an error comes up
    if (error.error != QJsonParseError::NoError)
    {
        qDebug() << "Error: " << error.errorString();
        return {};
    }

    QJsonObject root = doc.object();
    QJsonArray features = root["features"].toArray();

    // Going through all the roadworks
    for (auto feature : std::as_const(features)) {
        roadWork item;

        // Filter by municipality being Tampere
        QJsonObject featureObject = feature.toObject();
        QJsonObject properties = featureObject["properties"].toObject();

        // There is usually only one announcement, we take the info from the first one
        QJsonArray announcements = properties["announcements"].toArray();
        if (announcements.isEmpty()) {
            continue;
        }
        QJsonObject announcement = announcements[0].toObject();

        QJsonObject locationDetails = announcement["locationDetails"].toObject();
        QJsonObject roadAddressLocation = locationDetails["roadAddressLocation"].toObject();

        QJsonObject primaryPoint = roadAddressLocation["primaryPoint"].toObject();
        QJsonObject secondaryPoint = roadAddressLocation["secondaryPoint"].toObject();
        if (primaryPoint["municipality"].toString() != "Tampere") {
            if (secondaryPoint["municipality"].toString() != "Tampere") {
                continue;
            }
            // Get the alertCLocation from the Tampere one
            else {
                QJsonObject alertCLocation = secondaryPoint["alertCLocation"].toObject();
                item.alertCLocation = alertCLocation["name"].toString();
            }
        }
        // Get the alertCLocation from the Tampere one
        else {
            QJsonObject alertCLocation = primaryPoint["alertCLocation"].toObject();
            item.alertCLocation = alertCLocation["name"].toString();

            // Also get the second point if both are in Tampere
            if (secondaryPoint["municipality"].toString() == "Tampere") {
                QJsonObject alertCLocationSecond = secondaryPoint["alertCLocation"].toObject();
                item.alertCLocationSecond = alertCLocationSecond["name"].toString();
            }
        }

        // Get coordinates, lat, lon
        QJsonObject geometry = featureObject["geometry"].toObject();
        QString geometryType = geometry["type"].toString();

        // Multilines and points are stored differently in the API
        if (geometryType == "MultiLineString") {
            QJsonArray coords = geometry["coordinates"].toArray();
            for (const auto& line : std::as_const(coords)) {
                QVector<QGeoCoordinate> segment;
                for (const auto& point : line.toArray()) {
                    QJsonArray p = point.toArray();
                    segment.append(QGeoCoordinate(p[1].toDouble(), p[0].toDouble()));
                }
                item.lines.append(segment);
                item.coordinates += segment;   // flat copy so routecheck still works
            }
        } else if (geometryType == "Point") {
            QJsonArray point = geometry["coordinates"].toArray();
            QGeoCoordinate c(point[1].toDouble(), point[0].toDouble());
            item.coordinates.append(c);
            item.lines.append({c});
        }

        // Get roadwork id
        item.id = properties["situationId"].toString();

        // Get roadwork title
        item.title = announcement["title"].toString();

        // Get roadwork description
        QJsonObject location = announcement["location"].toObject();
        item.desc = location["description"].toString();

        // Get direction description if exists
        item.directionDesc = roadAddressLocation["directionDescription"].toString();

        // Get location details feature name
        QJsonArray locationFeatures = announcement["features"].toArray();
        for (auto feature : std::as_const(locationFeatures)) {
            item.names.append(feature.toObject().value("name").toString());
        }

        // Also taking only the first roadWorkPhase
        QJsonArray roadWorkPhases = announcement["roadWorkPhases"].toArray();
        if (roadWorkPhases.isEmpty()) {
            continue;
        }
        QJsonObject roadWorkPhase = roadWorkPhases[0].toObject();

        // Get start and end times and change to local time, filter out roadwork not in effect now
        QJsonObject timeAndDuration = roadWorkPhase["timeAndDuration"].toObject();

        QDateTime start = QDateTime::fromString(timeAndDuration["startTime"].toString(), Qt::ISODate).toLocalTime();
        QDateTime end = QDateTime::fromString(timeAndDuration["endTime"].toString(), Qt::ISODate).toLocalTime();

        if (QDateTime::currentDateTime() > start  && QDateTime::currentDateTime() < end) {
            item.startTime.append(start.toString("dd.MM.yyyy HH:mm"));
            item.endTime.append(end.toString("dd.MM.yyyy HH:mm"));
        }
        else {
            continue;
        }

        // Get weekday(s) if exists, translate to Finnish
        QJsonArray workingHours = roadWorkPhase["workingHours"].toArray();

        QMap<QString, QString> weekdayTranslations{
            {"Monday", "maanantai"},
            {"Tuesday", "tiistai"},
            {"Wednesday", "keskiviikko"},
            {"Thursday", "torstai"},
            {"Friday", "perjantai"},
            {"Saturday", "lauantai"},
            {"Sunday", "sunnuntai"}
        };

        QStringList dayOrder{
            "Monday",
            "Tuesday",
            "Wednesday",
            "Thursday",
            "Friday",
            "Saturday",
            "Sunday"
        };

        QSet<QString> presentDays;

        for (const auto& time : std::as_const(workingHours))
        {
            presentDays.insert(
                time.toObject().value("weekday").toString());
        }

        for (const auto& day : dayOrder)
        {
            if (presentDays.contains(day))
            {
                item.weekday.append(
                    weekdayTranslations[day]);
            }
        }

        // Get work description
        QJsonArray workTypes = roadWorkPhase["workTypes"].toArray();
        for (auto workType : std::as_const(workTypes)) {
            QJsonObject workTypeObject = workType.toObject();

            QString desc = workTypeObject["description"].toString();
            if (desc != "") {
                item.workDesc.append(desc);
            }
        }

        // Get the data update time
        item.updateTime = QDateTime::fromString(
                              properties["dataUpdatedTime"].toString(),
                              Qt::ISODate)
                              .toLocalTime()
                              .toString("dd.MM.yyyy HH:mm");

        roadworks.append(item);
    }
    return roadworks;
}

QByteArray roadWorksAPI::GetRoadWorks()
{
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

    // Handle error, don't add roadworks if one arises
    if (reply->error() != QNetworkReply::NoError)
    {
        qDebug() << "Roadworks API error" << reply->errorString();
        QByteArray error;
        return {};
    }

    // Received data
    QByteArray data = reply->readAll();

    return data;
}
