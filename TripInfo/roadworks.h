#include <QObject>
#include <QDebug>
#include <QList>
#include "roadWorkAPI.h"

class RoadWorks : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool visible READ visible NOTIFY visibleChanged)
    Q_PROPERTY(QVariantList roadWorkList READ roadWorkList NOTIFY roadWorksChanged)

public:
    explicit RoadWorks(QObject *parent = nullptr);

    Q_INVOKABLE void showRoadWorks(bool show);
    Q_INVOKABLE bool createRoadWorkMap();
    Q_INVOKABLE void updateRoadWorks();
    Q_INVOKABLE int countRoadWorksOnRoute(const QVariantList &routePath) const;

    bool visible() const;

    QVariantList roadWorkList() const {
        return m_roadWorkList;
    }

signals:
    void visibleChanged();
    void roadWorksChanged();

private:
    bool roadWorkLayerCreated = false;
    bool roadWorksVisible = true;

    QVariantList m_roadWorkList;
    QList<roadWorksAPI::roadWork> m_works;
};