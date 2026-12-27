#pragma once

#include <QObject>
#include <QPointer>
#include <QUrl>
#include <memory>
#include "ServiceInterfaces.h"

#ifdef KANTOS_LOCAL_MEDIA
#include <QAudioOutput>
#include <QMediaPlayer>
#endif

// User-home local media only. The decoder is created on demand, never at shell startup.
class LocalMediaService final : public QObject, public IMediaService {
    Q_OBJECT
    Q_PROPERTY(QString state READ state NOTIFY changed)
    Q_PROPERTY(QString kind READ kind NOTIFY changed)
    Q_PROPERTY(QString error READ error NOTIFY changed)
    Q_PROPERTY(QUrl source READ source NOTIFY changed)
    Q_PROPERTY(qint64 position READ position NOTIFY changed)
    Q_PROPERTY(qint64 duration READ duration NOTIFY changed)
    Q_PROPERTY(bool activeVideo READ activeVideo NOTIFY changed)
public:
    explicit LocalMediaService(const QString &allowedRoot, QObject *parent = nullptr);
    QStringList items() const override { return {}; }
    QString open(const QString &id) override { return openFile(id) ? state() : error(); }
    QString state() const { return m_state; }
    QString kind() const { return m_kind; }
    QString error() const { return m_error; }
    QUrl source() const { return m_source; }
    qint64 position() const;
    qint64 duration() const;
    bool activeVideo() const { return m_kind == QStringLiteral("video") && m_state != QStringLiteral("Stopped"); }
    Q_INVOKABLE bool openFile(const QString &path);
    Q_INVOKABLE void togglePlayback();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void seek(qint64 milliseconds);
    Q_INVOKABLE void attachVideoOutput(QObject *output);
signals:
    void changed();
private:
    QString m_root, m_state = QStringLiteral("No local media selected"), m_kind, m_error;
    QUrl m_source;
    QPointer<QObject> m_videoOutput;
#ifdef KANTOS_LOCAL_MEDIA
    std::unique_ptr<QAudioOutput> m_audio;
    std::unique_ptr<QMediaPlayer> m_player;
    void ensurePlayer();
#endif
};
