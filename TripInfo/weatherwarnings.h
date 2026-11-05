#ifndef WEATHERWARNINGS_H
#define WEATHERWARNINGS_H

#include <QObject>
#include <QDateTime>
#include <QStringList>
#include <QTimer>
#include <QXmlStreamReader>

class weatherwarnings : public QObject
{
    Q_OBJECT

public:
    weatherwarnings(QObject *parent = nullptr);

private:

};

#endif // WEATHERWARNINGS_H
