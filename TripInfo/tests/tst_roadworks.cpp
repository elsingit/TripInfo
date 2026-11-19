#include <QtTest>

class TestRoadworks : public QObject
{
    Q_OBJECT

private slots:
    void dummyTest()
    {
        QVERIFY(true);
    }
};

QTEST_MAIN(TestRoadworks)
#include "tst_roadworks.moc"