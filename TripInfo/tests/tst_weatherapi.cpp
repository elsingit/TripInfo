#include <QtTest>
#include "weatherapi.h"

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
    void irrelevantAreaFilteredOUt()
    {
        WeatherAPI api;

        QByteArray xml = R"(
<alert>
    <identifier>1</identifier>
    <msgType>Alert</msgType>
    <status>Actual</status>
    <info>
        <headline>Test</headline>
        <area>
            <areaDesc>Helsinki</areaDesc>
        </area>
    </info>
</alert>)";

        auto result = api.parse(xml);

        QCOMPARE(result.warnings.size(), 0);
    }
};

QTEST_GUILESS_MAIN(TestWeatherApi)
#include "tst_weatherapi.moc"