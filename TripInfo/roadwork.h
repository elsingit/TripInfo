#include <QObject>
#include <QDebug>

class RoadWork : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool visible
                   READ visible
                       NOTIFY visibleChanged)

public:
    explicit RoadWork(QObject *parent = nullptr);

    Q_INVOKABLE void showRoadWorks(bool show);
    Q_INVOKABLE bool createRoadWorkMap();

    bool visible() const;

signals:
    void visibleChanged();

private:
    bool roadWorkLayerCreated = false;
    bool roadWorksVisible = false;
};