#pragma once
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTimer>
#include <cstring>

class WeatherReply final : public QNetworkReply {
public:
    WeatherReply(const QNetworkRequest &request, QByteArray data, bool stalled, QObject *parent)
        : QNetworkReply(parent), bytes(std::move(data)) {
        setRequest(request); setUrl(request.url()); open(QIODevice::ReadOnly);
        setAttribute(QNetworkRequest::HttpStatusCodeAttribute, 200);
        if (!stalled) QTimer::singleShot(0, this, [this] { emit readyRead(); setFinished(true); emit finished(); });
    }
    void abort() override { setError(OperationCanceledError, "Test timeout"); setFinished(true); emit finished(); }
    qint64 bytesAvailable() const override { return bytes.size() - offset + QNetworkReply::bytesAvailable(); }
protected:
    qint64 readData(char *target, qint64 size) override {
        const auto count = qMin(size, qint64(bytes.size() - offset));
        if (!count) return -1;
        std::memcpy(target, bytes.constData() + offset, size_t(count)); offset += count; return count;
    }
private:
    QByteArray bytes;
    qint64 offset = 0;
};
class WeatherTransport final : public QNetworkAccessManager {
public:
    QByteArray response = R"({"current":{"rain":1,"showers":0}})";
    bool stalled = false;
    int requests = 0;
protected:
    QNetworkReply *createRequest(Operation, const QNetworkRequest &request, QIODevice *) override {
        ++requests;
        return new WeatherReply(request, response, stalled, this);
    }
};
