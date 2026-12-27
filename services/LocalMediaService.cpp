#include "LocalMediaService.h"

#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QMimeDatabase>
#include <QtMath>
#ifdef KANTOS_LOCAL_MEDIA
#include <QMediaMetaData>
#include <QVideoSink>
#include <QVideoFrame>
#include <QDebug>
#endif

LocalMediaService::LocalMediaService(const QString &allowedRoot, QObject *parent) : QObject(parent),
    m_root(QFileInfo(allowedRoot).canonicalFilePath()) {}

qint64 LocalMediaService::position() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player ? m_player->position() : 0;
#else
    return 0;
#endif
}
qint64 LocalMediaService::duration() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player ? m_player->duration() : 0;
#else
    return 0;
#endif
}
bool LocalMediaService::playing() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player && m_player->isPlaying();
#else
    return false;
#endif
}
bool LocalMediaService::seekable() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player && m_player->isSeekable();
#else
    return false;
#endif
}
int LocalMediaService::volume() const {
#ifdef KANTOS_LOCAL_MEDIA
    if (m_audio) return qBound(0, qRound(m_audio->volume() * 100.0f), 100);
#endif
    return m_volume;
}
bool LocalMediaService::muted() const {
#ifdef KANTOS_LOCAL_MEDIA
    if (m_audio) return m_audio->isMuted();
#endif
    return m_muted;
}
bool LocalMediaService::hasVideo() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player && m_player->hasVideo();
#else
    return false;
#endif
}
int LocalMediaService::videoTrackCount() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player ? m_player->videoTracks().size() : 0;
#else
    return 0;
#endif
}
int LocalMediaService::activeVideoTrack() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player ? m_player->activeVideoTrack() : -1;
#else
    return -1;
#endif
}
int LocalMediaService::audioTrackCount() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player ? m_player->audioTracks().size() : 0;
#else
    return 0;
#endif
}
int LocalMediaService::errorCode() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player ? int(m_player->error()) : 0;
#else
    return 0;
#endif
}
bool LocalMediaService::localVideoSinkAttached() const {
#ifdef KANTOS_LOCAL_MEDIA
    return m_player && m_videoOutput && m_player->videoSink();
#else
    return false;
#endif
}
QString LocalMediaService::mediaStatus() const {
#ifdef KANTOS_LOCAL_MEDIA
    if (!m_player) return QStringLiteral("No media");
    switch (m_player->mediaStatus()) {
    case QMediaPlayer::LoadingMedia: return QStringLiteral("Loading");
    case QMediaPlayer::LoadedMedia: return QStringLiteral("Loaded");
    case QMediaPlayer::BufferingMedia: return QStringLiteral("Buffering");
    case QMediaPlayer::BufferedMedia: return QStringLiteral("Buffered");
    case QMediaPlayer::EndOfMedia: return QStringLiteral("Finished");
    case QMediaPlayer::InvalidMedia: return QStringLiteral("Invalid media");
    default: return QStringLiteral("Idle");
    }
#else
    return QStringLiteral("Qt Multimedia unavailable");
#endif
}

#ifdef KANTOS_LOCAL_MEDIA
void LocalMediaService::ensurePlayer() {
    if (m_player) return;
    m_player.reset(new QMediaPlayer(this));
    m_audio.reset(new QAudioOutput(this));
    m_player->setAudioOutput(m_audio.get());
    m_audio->setVolume(float(m_volume) / 100.0f);
    m_audio->setMuted(m_muted);
    connect(m_audio.get(), &QAudioOutput::volumeChanged, this, [this](float value) {
        m_volume = qBound(0, qRound(value * 100.0f), 100); emit changed();
    });
    connect(m_audio.get(), &QAudioOutput::mutedChanged, this, [this](bool value) {
        m_muted = value; emit changed();
    });
    if (m_videoOutput) m_player->setVideoSink(m_videoOutput->property("videoSink").value<QVideoSink *>());
    connect(m_player.get(), &QMediaPlayer::positionChanged, this, &LocalMediaService::changed);
    connect(m_player.get(), &QMediaPlayer::durationChanged, this, &LocalMediaService::changed);
    connect(m_player.get(), &QMediaPlayer::seekableChanged, this, &LocalMediaService::changed);
    connect(m_player.get(), &QMediaPlayer::hasVideoChanged, this, &LocalMediaService::changed);
    connect(m_player.get(), &QMediaPlayer::tracksChanged, this, &LocalMediaService::changed);
    connect(m_player.get(), &QMediaPlayer::activeTracksChanged, this, &LocalMediaService::changed);
    connect(m_player.get(), &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus status) {
        if (m_source.isEmpty()) return;
        if (status == QMediaPlayer::EndOfMedia) m_state = QStringLiteral("Finished");
        else if (status == QMediaPlayer::InvalidMedia) { m_state = QStringLiteral("Playback error"); m_error = m_player->errorString().left(160); }
        emit changed();
    });
    connect(m_player.get(), &QMediaPlayer::errorOccurred, this, [this](QMediaPlayer::Error, const QString &message) {
        m_error = message.left(160); m_state = QStringLiteral("Playback error");
        qWarning().noquote() << "Local media playback error:" << m_error; emit changed();
    });
    connect(m_player.get(), &QMediaPlayer::playbackStateChanged, this, [this](QMediaPlayer::PlaybackState state) {
        if (m_source.isEmpty()) return;
        if (state == QMediaPlayer::PlayingState) m_state = QStringLiteral("Playing");
        else if (state == QMediaPlayer::PausedState) m_state = QStringLiteral("Paused");
        else if (m_state != QStringLiteral("Playback error") && m_player->mediaStatus() != QMediaPlayer::EndOfMedia)
            m_state = QStringLiteral("Stopped");
        emit changed();
    });
}
#endif

bool LocalMediaService::openFile(const QString &path) {
    const QFileInfo file(path);
    const QString canonical = file.canonicalFilePath();
    if (m_root.isEmpty() || !file.isFile() || !file.isReadable() || file.isSymLink() ||
        (!canonical.startsWith(m_root + QDir::separator()) && canonical != m_root)) {
        m_error = QStringLiteral("Local file unavailable or outside the allowed root"); emit changed(); return false;
    }
    const QString mime = QMimeDatabase().mimeTypeForFile(file, QMimeDatabase::MatchExtension).name();
    const bool image = mime.startsWith(QStringLiteral("image/"));
    const bool video = mime.startsWith(QStringLiteral("video/"));
    const bool audio = mime.startsWith(QStringLiteral("audio/"));
    if (!image && !video && !audio) {
        m_error = QStringLiteral("Unsupported media type"); emit changed(); return false;
    }
#ifndef KANTOS_LOCAL_MEDIA
    if (!image) { m_error = QStringLiteral("Qt Multimedia is unavailable"); emit changed(); return false; }
#endif
#ifdef Q_OS_MACOS
    if (!image && QGuiApplication::platformName() != QStringLiteral("cocoa")) {
        m_error = QStringLiteral("macOS media decoding requires a desktop session");
        emit changed(); return false;
    }
#endif
    stop();
    m_videoFrames = 0;
    m_frameWidth = m_frameHeight = 0;
    m_source = QUrl::fromLocalFile(canonical);
    m_kind = image ? QStringLiteral("image") : video ? QStringLiteral("video") : QStringLiteral("audio");
    m_error.clear();
    if (image) m_state = QStringLiteral("Viewing image");
#ifdef KANTOS_LOCAL_MEDIA
    else {
        ensurePlayer(); m_player->setSource(m_source); m_state = QStringLiteral("Loading");
        if (m_videoOutput && m_player->videoSink()) attachVideoOutput(m_videoOutput);
        // Video starts only after QML supplies a visible sink; audio can start immediately.
        if (audio) m_player->play();
    }
#endif
    emit changed(); return true;
}

void LocalMediaService::play() {
#ifdef KANTOS_LOCAL_MEDIA
    if (!m_player || (m_kind != QStringLiteral("audio") && m_kind != QStringLiteral("video"))) return;
    if (m_kind == QStringLiteral("video") && !m_player->videoSink()) {
        m_error = QStringLiteral("Video surface unavailable"); m_state = QStringLiteral("Playback error"); emit changed(); return;
    }
    if (m_player->mediaStatus() == QMediaPlayer::EndOfMedia) m_player->setPosition(0);
    m_error.clear(); m_player->play();
#endif
}
void LocalMediaService::pause() {
#ifdef KANTOS_LOCAL_MEDIA
    if (m_player) m_player->pause();
#endif
}
void LocalMediaService::togglePlayback() { if (playing()) pause(); else play(); }
void LocalMediaService::stop() {
    ++m_sessionSerial;
    m_source = QUrl(); m_kind.clear(); m_error.clear(); m_state = QStringLiteral("No local media selected");
#ifdef KANTOS_LOCAL_MEDIA
    if (m_player) { m_player->stop(); m_player->setSource(QUrl()); }
#endif
    emit changed();
}
void LocalMediaService::seek(qint64 milliseconds) {
#ifdef KANTOS_LOCAL_MEDIA
    if (m_player && m_player->isSeekable()) m_player->setPosition(qBound<qint64>(0, milliseconds, m_player->duration()));
#else
    Q_UNUSED(milliseconds)
#endif
}
void LocalMediaService::setVolume(int percent) {
    m_volume = qBound(0, percent, 100);
#ifdef KANTOS_LOCAL_MEDIA
    if (m_audio) m_audio->setVolume(float(m_volume) / 100.0f);
#endif
    emit changed();
}
void LocalMediaService::adjustVolume(int delta) { setVolume(volume() + delta); }
void LocalMediaService::setMuted(bool value) {
    m_muted = value;
#ifdef KANTOS_LOCAL_MEDIA
    if (m_audio) m_audio->setMuted(value);
#endif
    emit changed();
}
void LocalMediaService::toggleMute() { setMuted(!muted()); }
void LocalMediaService::attachVideoOutput(QObject *output) {
    m_videoOutput = output;
#ifdef KANTOS_LOCAL_MEDIA
    QObject::disconnect(m_frameConnection);
    if (m_player) {
        // QML VideoOutput exposes its sink directly; avoid relying on QObject output inference.
        m_player->setVideoSink(output ? output->property("videoSink").value<QVideoSink *>() : nullptr);
        if (output && m_player->videoSink()) {
            QVideoSink *sink = m_player->videoSink();
            const quint64 session = m_sessionSerial;
            m_frameConnection = connect(sink, &QVideoSink::videoFrameChanged, this,
                [this, sink, session](const QVideoFrame &frame) {
                    if (session != m_sessionSerial || !m_player || m_player->videoSink() != sink ||
                        m_player->source() != m_source || m_kind != QStringLiteral("video") || !frame.isValid()) return;
                    ++m_videoFrames;
                    if (m_videoFrames == 1) {
                        m_frameWidth = frame.width(); m_frameHeight = frame.height(); emit changed();
                    }
                });
            if (m_kind == QStringLiteral("video") && !m_source.isEmpty()) play();
        } else if (output && m_kind == QStringLiteral("video")) {
            m_error = QStringLiteral("Video output did not provide a sink");
            m_state = QStringLiteral("Playback error"); emit changed();
        }
    }
#endif
}
