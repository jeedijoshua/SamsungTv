#pragma once
#include <QObject>
#include <QSettings>
#include <QTimer>
#include <QDateTime>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <cmath>

class WeatherService final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY changed)
    Q_PROPERTY(double latitude READ latitude NOTIFY changed)
    Q_PROPERTY(double longitude READ longitude NOTIFY changed)
    Q_PROPERTY(bool raining READ raining NOTIFY changed)
    Q_PROPERTY(QString status READ status NOTIFY changed)
public:
    explicit WeatherService(QObject *parent = nullptr) : QObject(parent) {
        connect(&timer, &QTimer::timeout, this, [this] { emit changed(); refresh(); });
        timer.start(3600000);
        expiryTimer.start(60000);
        connect(&expiryTimer, &QTimer::timeout, this, [this] { emit changed(); });
        locationTimer.setSingleShot(true);
        connect(&locationTimer, &QTimer::timeout, this, [this] { refresh(); });
        QTimer::singleShot(0, this, [this] { refresh(); });
    }
    bool enabled() const { return settings.value("weather/enabled", false).toBool(); }
    double latitude() const { return settings.value("weather/latitude", 0).toDouble(); }
    double longitude() const { return settings.value("weather/longitude", 0).toDouble(); }
    bool raining() const {
        const auto age = QDateTime::currentSecsSinceEpoch() - settings.value("weather/time", 0).toLongLong();
        return enabled() && age >= 0 && age < 7200 && settings.value("weather/rain", false).toBool();
    }
    QString status() const { return enabled() ? message : QStringLiteral("Off · enable to share coordinates with Open-Meteo"); }
    void setEnabled(bool value) { settings.setValue("weather/enabled", value); ++generation; emit changed(); refresh(); }
    Q_INVOKABLE void setLocation(double lat, double lon) {
        if (!std::isfinite(lat) || !std::isfinite(lon) || lat < -90 || lat > 90 || lon < -180 || lon > 180) return;
        settings.setValue("weather/latitude", lat); settings.setValue("weather/longitude", lon);
        settings.remove("weather/time"); ++generation; emit changed(); locationTimer.start(1000);
    }
    static bool parse(const QByteArray &bytes, bool &rain) {
        if (bytes.size() > 16384) return false;
        const auto current = QJsonDocument::fromJson(bytes).object().value("current").toObject();
        const auto rainValue = current.value("rain"), showers = current.value("showers");
        if (!rainValue.isDouble() || !showers.isDouble() || rainValue.toDouble() < 0 || showers.toDouble() < 0) return false;
        rain = rainValue.toDouble() > 0 || showers.toDouble() > 0;
        return true;
    }
    Q_INVOKABLE void refresh() {
        if (!enabled() || busy || locationTimer.isActive()) return;
        const auto age = QDateTime::currentSecsSinceEpoch() - settings.value("weather/time", 0).toLongLong();
        if (age >= 0 && age < 3600) { message = "Cached · Open-Meteo"; emit changed(); return; }
        busy = true; const int requestGeneration = generation;
        QNetworkRequest request(QUrl(QString("https://api.open-meteo.com/v1/forecast?latitude=%1&longitude=%2&current=rain,showers&forecast_days=1").arg(latitude()).arg(longitude())));
        request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
        auto *reply = network.get(request);
        reply->setReadBufferSize(16385);
        connect(reply, &QNetworkReply::readyRead, this, [reply] { if (reply->bytesAvailable() > 16384) reply->abort(); });
        QTimer::singleShot(15000, reply, [reply] { if (!reply->isFinished()) reply->abort(); });
        connect(reply, &QNetworkReply::finished, this, [this, reply, requestGeneration] {
            busy = false;
            if (requestGeneration != generation) { reply->deleteLater(); refresh(); return; }
            bool rain = false;
            if (reply->error() == QNetworkReply::NoError && reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() == 200 && parse(reply->readAll(), rain)) {
                settings.setValue("weather/rain", rain); settings.setValue("weather/time", QDateTime::currentSecsSinceEpoch());
                message = "Updated · Open-Meteo";
            } else message = "Offline/error · cached up to 2 hours, then schedule";
            reply->deleteLater(); emit changed();
        });
    }
signals:
    void changed();
private:
    QSettings settings{"KantOS", "KantOS"};
    QNetworkAccessManager network;
    QTimer timer;
    QTimer expiryTimer;
    QTimer locationTimer;
    QString message = "Waiting for weather";
    bool busy = false;
    int generation = 0;
};
