#include "weatherwarnings.h"

#include <QXmlStreamReader>

//converts the struct into a QVariantMap for QML
QVariantMap weatherwarning::toVariantMap() const
{
    return {
        {"id", id}, {"event", event}, {"severity", severity},
        {"urgency", urgency}, {"certainty", certainty},
        {"headline", headline}, {"description", description},
        {"instruction", instruction}, {"areas", areas},
        {"sent", sent}, {"onset", onset}, {"expires", expires}
    };
}

//constructor
weatherwarnings::weatherwarnings(QObject *parent)
    : QObject(parent)
{

}


