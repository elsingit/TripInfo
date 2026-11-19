#include <QtTest>
#include <QSignalSpy>
#include "roadworks.h"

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

};

QTEST_MAIN(TestRoadworks)
#include "tst_roadworks.moc"