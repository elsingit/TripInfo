#include "weatherwarnings.h"
#include "weatherapi.h"

#include <QDebug>
#include <QXmlStreamReader>
#include <algorithm>

namespace {
    constexpr int pollIntervalMs = 15 * 60 * 1000;
    constexpr int lookAheadHours = 12;
}

//constructor
weatherwarnings::weatherwarnings(QObject *parent)
    : QObject(parent)
    , w_api(new WeatherAPI(this))
{
    connect(w_api, &WeatherAPI::warningsFetched,
            this, &weatherwarnings::applyResult);
    connect(w_api, &WeatherAPI::fetchFailure,
            this, &weatherwarnings::setError);

    timer.setInterval(pollIntervalMs);
    connect(&timer, &QTimer::timeout, this, &weatherwarnings::refresh);
    timer.start();

    refresh();
}

void weatherwarnings::refresh()
{
    w_api->fetch();
}

void weatherwarnings::showWeatherWarnings(bool show)
{
    if (weatherWarningsVisible == show)
        return;

    weatherWarningsVisible = show;
    emit visibleChanged();

    qDebug() << "Weather warnings visible:" << weatherWarningsVisible;
}

bool weatherwarnings::visible() const
{
    return weatherWarningsVisible;
}

//replaces stored warnings with the newly parsed set of warnings
//WeatherResult travels through signal by const reference
void weatherwarnings::applyResult(const WeatherResult &result) {
    warnings.clear();
    for (const weatherwarning &w : result.warnings)
        warnings.insert(w.id, w);
    removeExpired();

    lastUpdated = QDateTime::currentDateTime();
    setError(result.error);
    emit warningsChanged();

    qDebug() << "Fetched OK, relevant warnings:" << warnings.size();
    for (const weatherwarning &w : std::as_const(warnings))
        qDebug() << " -" << w.event << w.severity << w.areas << "until" << w.expires;
    if (!error.isEmpty())
        qDebug() << "Error:" << error;
}

bool weatherwarnings::removeExpired()
{
    const QDateTime now = QDateTime::currentDateTime();
    return warnings.removeIf([&now](auto it) {
        return it.value().expires.isValid() && it.value().expires < now;
    }) > 0;
}

void weatherwarnings::setError(const QString &e)
{
    error = e;
    if (!e.isEmpty())
        qDebug() << "Fetch failed:" << e;
}

//only warnings that are current or will apply within 12 hours
//are added to the list
QVariantList weatherwarnings::warningList() const
{
    const QDateTime now = QDateTime::currentDateTime();
    const QDateTime horizon = now.addSecs(lookAheadHours * 60 * 60);

    QList<weatherwarning> relevant;
    for (const weatherwarning &w : std::as_const(warnings)) {
        const bool expired = w.expires.isValid() && w.expires < now;
        const bool startsTooLate = w.onset.isValid() && w.onset > horizon;

        if (!expired && !startsTooLate)
            relevant << w;
    }

    std::sort(relevant.begin(), relevant.end(),
              [](const weatherwarning &a, const weatherwarning &b) {
                  return a.onset < b.onset;
              });

    QVariantList list;
    for (const weatherwarning &w : std::as_const(relevant))
        list << w.toVariantMap();
    return list;
}

int weatherwarnings::getWarningAmount() {
    return warnings.size();
}