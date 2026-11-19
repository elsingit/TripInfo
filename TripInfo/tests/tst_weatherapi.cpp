#include <QtTest>

class TestWeatherApi : public QObject
{
    Q_OBJECT

private slots:
    void dummyTest()
    {
        QVERIFY(true);
    }
};

QTEST_GUILESS_MAIN(TestWeatherApi)
#include "tst_weatherapi.moc"