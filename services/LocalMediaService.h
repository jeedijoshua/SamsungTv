#pragma once

#include <QObject>
#include <QPointer>
#include <QUrl>
#include <QMetaObject>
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
    Q_PROPERTY(bool playing READ playing NOTIFY changed)
    Q_PROPERTY(bool seekable READ seekable NOTIFY changed)
    Q_PROPERTY(int volume READ volume NOTIFY changed)
    Q_PROPERTY(bool muted READ muted NOTIFY changed)
    Q_PROPERTY(int videoFrames READ videoFrames NOTIFY changed)
    Q_PROPERTY(int frameWidth READ frameWidth NOTIFY changed)
    Q_PROPERTY(int frameHeight READ frameHeight NOTIFY changed)
    Q_PROPERTY(QString mediaStatus READ mediaStatus NOTIFY changed)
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
    bool playing() const;
    bool seekable() const;
    int volume() const;
    bool muted() const;
    int videoFrames() const { return m_videoFrames; }
    int frameWidth() const { return m_frameWidth; }
    int frameHeight() const { return m_frameHeight; }
    bool hasVideo() const;
    int videoTrackCount() const;
    int activeVideoTrack() const;
    int audioTrackCount() const;
    int errorCode() const;
    bool localVideoSinkAttached() const;
    quint64 sessionSerial() const { return m_sessionSerial; }
    QString mediaStatus() const;
    Q_INVOKABLE bool openFile(const QString &path);
    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void togglePlayback();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void seek(qint64 milliseconds);
    Q_INVOKABLE void setVolume(int percent);
    Q_INVOKABLE void adjustVolume(int delta);
    Q_INVOKABLE void setMuted(bool value);
    Q_INVOKABLE void toggleMute();
    Q_INVOKABLE void attachVideoOutput(QObject *output);
signals:
    void changed();
private:
    QString m_root, m_state = QStringLiteral("No local media selected"), m_kind, m_error;
    QUrl m_source;
    QPointer<QObject> m_videoOutput;
    int m_volume = 100;
    bool m_muted = false;
    int m_videoFrames = 0;
    int m_frameWidth = 0, m_frameHeight = 0;
    quint64 m_sessionSerial = 0;
#ifdef KANTOS_LOCAL_MEDIA
    QMetaObject::Connection m_frameConnection;
    std::unique_ptr<QAudioOutput> m_audio;
    std::unique_ptr<QMediaPlayer> m_player;
    void ensurePlayer();
#endif
};
