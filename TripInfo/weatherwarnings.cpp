#include "weatherwarnings.h"
#include "weatherapi.h"

#include <QXmlStreamReader>

namespace {
constexpr int kPollIntervalMs = 15 * 60 * 1000;
}


//constructor
weatherwarnings::weatherwarnings(QObject *parent)
    : QObject(parent)
    , w_api(new WeatherAPI(this))
{
    load();

    connect(w_api, &WeatherAPI::warningsFetched,
            this, &weatherwarnings::applyResult);
    connect(w_api, &WeatherAPI::fetchFailure,
            this, &weatherwarnings::setError);

    timer.setInterval(kPollIntervalMs);
    connect(&timer, &QTimer::timeout, this, &weatherwarnings::refresh);
    timer.start();

    refresh();
}

void weatherwarnings::refresh()
{
    w_api->fetch();
}

void weatherwarnings::applyResult(const WeatherResult &result) {}

