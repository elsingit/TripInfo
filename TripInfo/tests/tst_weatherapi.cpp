#include <QtTest>
#include "weatherapi.h"

namespace {

// Builds one CAP alert for tests
QByteArray alertXml(const QString &id,
                    const QString &area,
                    const QString &msgType = "Alert",
                    const QString &status = "Actual",
                    const QString &references = QString(),
                    const QString &headline = "Test headline")
{
    return QString(R"(
<alert>
    <identifier>%1</identifier>
    <msgType>%2</msgType>
    <status>%3</status>
    <references>%4</references>
    <info>
        <event>Thunderstorm</event>
        <severity>Moderate</severity>
        <headline>%5</headline>
        <expires>2099-01-01T00:00:00+02:00</expires>
        <area><areaDesc>%6</areaDesc></area>
    </info>
</alert>)")
        .arg(id, msgType, status, references, headline, area)
        .toUtf8();
}

} // namespace

class TestWeatherApi : public QObject
{
    Q_OBJECT

private slots:
    //Tests that invalid XML sets an error
    void invalidXMLSetsError()
    {
        WeatherAPI api;

        auto result = api.parse("<broken");
        QVERIFY(!result.ok());
        QVERIFY(!result.error.isEmpty());
    }
    //empty Documents return no warnings
    void emptyDocumentReturnsNoWarnings()
    {
        WeatherAPI api;

        auto result = api.parse("");
        QVERIFY(!result.ok());
        QCOMPARE(result.warnings.size(), 0);
    }
    //irrelevant areas are filtered out, XML alert used to test area filtering
    void irrelevantAreaFilteredOut()
    {
        WeatherAPI api;
        auto result = api.parse(alertXml("1", "Helsinki"));

        QVERIFY(result.ok());
        QCOMPARE(result.warnings.size(), 0);
    }
    void tampereAlertIsParsed()
    {
        WeatherAPI api;

        auto result = api.parse(alertXml("2", "Tampere", "Alert", "Actual",
                                         "", "Thunderstorm warning"));

        QVERIFY(result.ok());
        QCOMPARE(result.warnings.size(), 1);

        const auto &w = result.warnings.first();
        QCOMPARE(w.id, QString("2"));
        QCOMPARE(w.headline, QString("Thunderstorm warning"));
        QCOMPARE(w.event, QString("Thunderstorm"));
        QCOMPARE(w.severity, QString("Moderate"));
        QCOMPARE(w.areas, QStringList{"Tampere"});
        QVERIFY(w.expires.isValid());
    }
    //an update replaces the alert it references
    void updateReplacesOldAlert()
    {
        WeatherAPI api;

        QByteArray xml = "<alerts>"
                         + alertXml("8", "Tampere")
                         + alertXml("9", "Tampere", "Update", "Actual",
                                    "sender,8,2026-11-23T10:00:00+02:00")
                         + "</alerts>";

        auto result = api.parse(xml);

        QCOMPARE(result.warnings.size(), 1);
        QCOMPARE(result.warnings.first().id, QString("9"));
    }
    //a cancel removed the alert it is referencing
    void cancelRemovesOldAlert()
    {
        WeatherAPI api;

        QByteArray xml = "<alerts>"
                         + alertXml("10", "Tampere")
                         + alertXml("11", "Tampere", "Cancel", "Actual",
                                    "sender,10,2026-11-23T10:00:00+02:00")
                         + "</alerts>";

        auto result = api.parse(xml);

        QCOMPARE(result.warnings.size(), 0);
    }
};

QTEST_GUILESS_MAIN(TestWeatherApi)
#include "tst_weatherapi.moc"