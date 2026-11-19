#include <QObject>
#include <QDebug>
#include "roadWorkAPI.h"

class RoadWorks : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool visible
                   READ visible
                       NOTIFY visibleChanged)

public:
    explicit RoadWorks(QObject *parent = nullptr);

    Q_INVOKABLE void showRoadWorks(bool show);
    Q_INVOKABLE bool createRoadWorkMap();
    Q_INVOKABLE void updateRoadWorks();

    bool visible() const;

signals:
    void visibleChanged();

private:
    bool roadWorkLayerCreated = false;
    bool roadWorksVisible = false;
};