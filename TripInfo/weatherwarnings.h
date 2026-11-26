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
    Q_PROPERTY(bool visible READ visible NOTIFY visibleChanged)
    Q_PROPERTY(QVariantList warningList READ warningList NOTIFY warningsChanged)

public:
    weatherwarnings(QObject *parent = nullptr);
    Q_INVOKABLE void refresh(); //Q_INVOKABLE makes this callable from QML
    Q_INVOKABLE void showWeatherWarnings(bool show);
    bool visible() const;
    QVariantList warningList() const;
    Q_INVOKABLE int getWarningAmount();

signals:
    void visibleChanged();
    void warningsChanged();

private:
    void applyResult(const WeatherResult &result);
    bool removeExpired();
    void setError(const QString &e);

    WeatherAPI *w_api = nullptr;
    QTimer timer;
    QHash<QString, weatherwarning> warnings;

    QDateTime lastUpdated;
    QString error;

    bool weatherWarningsVisible = true;
};

#endif // WEATHERWARNINGS_H