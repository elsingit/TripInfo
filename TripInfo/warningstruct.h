#ifndef WARNINGSTRUCT_H
#define WARNINGSTRUCT_H

#include <QDateTime>
#include <QString>
#include <QStringList>
#include <QVariantMap>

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

#endif // WARNINGSTRUCT_H
