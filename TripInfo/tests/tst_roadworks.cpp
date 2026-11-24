#include <QtTest>
#include <QSignalSpy>
#include "roadworks.h"
#include "roadWorkAPI.h"

namespace {

// Builds a minimal Digitraffic traffic-message feature collection
QByteArray roadworkJson(const QString &municipality, const QString &id)
{
    return QString(R"({
  "type": "FeatureCollection",
  "features": [{
    "type": "Feature",
    "geometry": {
      "type": "MultiLineString",
      "coordinates": [[[23.76, 61.50], [23.77, 61.51]]]
    },
    "properties": {
      "situationId": "%2",
      "announcements": [{
        "title": "Test roadwork",
        "location": { "description": "Test road", "directionDescription": "" },
        "locationDetails": { "roadAddressLocation": {
          "primaryPoint": { "municipality": "%1",
                            "alertCLocation": { "name": "Test junction" } },
          "secondaryPoint": { "municipality": "%1",
                              "alertCLocation": { "name": "Second junction" } }
        } },
        "features": [{ "name": "Lane closed" }],
        "roadWorkPhases": [{
          "workingHours": [{ "weekday": "Monday" }],
          "timeAndDuration": { "startTime": "2026-11-23T08:00:00Z",
                               "endTime": "2026-11-30T16:00:00Z" },
          "workTypes": [{ "description": "Resurfacing" }]
        }]
      }]
    }
  }]
})").arg(municipality, id).toUtf8();
}

} // namespace

class TestRoadworks : public QObject
{
    Q_OBJECT

private slots:
    //tests that roadworks are visible by default
    void visibleIsTrueByDefault()
    {
        RoadWorks roadworks;

        QVERIFY(roadworks.visible());
    }
    //tests that changiing visibility emits the visibleChanged signal
    void visibilitySignalEmitted()
    {
        RoadWorks roadworks;

        QSignalSpy spy(&roadworks, &RoadWorks::visibleChanged);

        roadworks.showRoadWorks(false);

        QCOMPARE(spy.count(), 1);
    }
    //brokenJSOn gives no roadworks
    void invalidJSON()
    {
        roadWorksAPI api;
        QByteArray data = "{ not json";

        QCOMPARE(api.parseRoadWorks(data).size(), 0);
    }

    //a roadwork in Tampere is parsed and its fields are read
    void tampereRoadworkIsParsed()
    {
        roadWorksAPI api;
        QByteArray data = roadworkJson("Tampere","GUID1");

        auto result = api.parseRoadWorks(data);

        QCOMPARE(result.size(), 1);
        QCOMPARE(result.first().id, QString("GUID1"));
        QCOMPARE(result.first().title, QString("Test roadwork"));
        QCOMPARE(result.first().alertCLocation, QString("Test junction"));
        QCOMPARE(result.first().coordinates.size(), 2);
        QCOMPARE(result.first().weekday.first(), QString("maanantai"));
        QCOMPARE(result.first().workDesc.first(), QString("Resurfacing"));

    }

    // Roadworks outside Tampere are filtered out
    void otherMunicipalityIsFilteredOut()
    {
        roadWorksAPI api;
        QByteArray data = roadworkJson("Helsinki", "GUID2");

        QCOMPARE(api.parseRoadWorks(data).size(), 0);
    }
};

QTEST_MAIN(TestRoadworks)
#include "tst_roadworks.moc"