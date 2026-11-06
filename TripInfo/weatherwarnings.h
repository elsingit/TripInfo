#ifndef WEATHERWARNINGS_H
#define WEATHERWARNINGS_H

#include <QObject>
#include <QDateTime>
#include <QStringList>
#include <QTimer>
#include <QXmlStreamReader>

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

private:
    void applyResult(); //ADD PARAMETERS
    //WeatherAPI w_api;

};

#endif // WEATHERWARNINGS_H

//koko maa, keski-suomi