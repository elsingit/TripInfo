#ifndef WEATHERWARNINGS_H
#define WEATHERWARNINGS_H

#include <QObject>
#include <QDateTime>
#include <QHash>
#include <QStringList>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>

//forward declarations for a pointer
//surely there is an easier way to do this??
class WeatherAPI;
struct WeatherResult;

//data container for one warning
struct weatherwarning
{
    QString id;
    QString event;
    QString severity;
    QString urgency;
    QString certainty;
    QString headline;
    QString description;
    QString instruction;
    QStringList areas;
    QDateTime sent;
    QDateTime onset;
    QDateTime expires;

    //converts the struct into a QVariantMap for QML
    QVariantMap toVariantMap() const
    {
        return {
            {"id", id}, {"event", event}, {"severity", severity},
            {"urgency", urgency}, {"certainty", certainty},
            {"headline", headline}, {"description", description},
            {"instruction", instruction}, {"areas", areas},
            {"sent", sent}, {"onset", onset}, {"expires", expires}
        };
    }
};

class weatherwarnings : public QObject
{
    Q_OBJECT

public:
    weatherwarnings(QObject *parent = nullptr);
    Q_INVOKABLE void refresh(); //Q_INVOKABLE makes this callable from QML

private:
    void applyResult(const WeatherResult &result);
    bool removeExpired();
    void setError(const QString &e);
    void save() const;
    void load();
    QString storagePath() const;

    WeatherAPI *w_api = nullptr;
    QTimer timer;
    QHash<QString, weatherwarning> warnings;

    QDateTime lastUpdated;
    QString error;
};

#endif // WEATHERWARNINGS_H