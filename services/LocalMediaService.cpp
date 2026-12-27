#include "LocalMediaService.h"

#include <QDir>
#include <QFileInfo>
#include <QMimeDatabase>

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

#ifdef KANTOS_LOCAL_MEDIA
void LocalMediaService::ensurePlayer() {
    if (m_player) return;
    m_player.reset(new QMediaPlayer(this));
    m_audio.reset(new QAudioOutput(this));
    m_player->setAudioOutput(m_audio.get());
    if (m_videoOutput) m_player->setVideoOutput(m_videoOutput);
    connect(m_player.get(), &QMediaPlayer::positionChanged, this, &LocalMediaService::changed);
    connect(m_player.get(), &QMediaPlayer::durationChanged, this, &LocalMediaService::changed);
    connect(m_player.get(), &QMediaPlayer::errorOccurred, this, [this](QMediaPlayer::Error, const QString &message) {
        m_error = message.left(160); m_state = QStringLiteral("Playback error"); emit changed();
    });
    connect(m_player.get(), &QMediaPlayer::playbackStateChanged, this, [this](QMediaPlayer::PlaybackState state) {
        if (m_source.isEmpty()) return;
        if (state == QMediaPlayer::PlayingState) m_state = QStringLiteral("Playing");
        else if (state == QMediaPlayer::PausedState) m_state = QStringLiteral("Paused");
        else if (m_state != QStringLiteral("Playback error")) m_state = QStringLiteral("Stopped");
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
    stop();
    m_source = QUrl::fromLocalFile(canonical);
    m_kind = image ? QStringLiteral("image") : video ? QStringLiteral("video") : QStringLiteral("audio");
    m_error.clear();
    if (image) m_state = QStringLiteral("Viewing image");
#ifdef KANTOS_LOCAL_MEDIA
    else { ensurePlayer(); m_player->setSource(m_source); m_state = QStringLiteral("Loading"); m_player->play(); }
#endif
    emit changed(); return true;
}

void LocalMediaService::togglePlayback() {
#ifdef KANTOS_LOCAL_MEDIA
    if (!m_player || (m_kind != QStringLiteral("audio") && m_kind != QStringLiteral("video"))) return;
    if (m_player->playbackState() == QMediaPlayer::PlayingState) m_player->pause(); else m_player->play();
#endif
}
void LocalMediaService::stop() {
#ifdef KANTOS_LOCAL_MEDIA
    if (m_player) { m_player->stop(); m_player->setSource(QUrl()); }
#endif
    m_source = QUrl(); m_kind.clear(); m_error.clear(); m_state = QStringLiteral("No local media selected"); emit changed();
}
void LocalMediaService::seek(qint64 milliseconds) {
#ifdef KANTOS_LOCAL_MEDIA
    if (m_player && m_player->isSeekable()) m_player->setPosition(qBound<qint64>(0, milliseconds, m_player->duration()));
#else
    Q_UNUSED(milliseconds)
#endif
}
void LocalMediaService::attachVideoOutput(QObject *output) {
    m_videoOutput = output;
#ifdef KANTOS_LOCAL_MEDIA
    if (m_player) m_player->setVideoOutput(output);
#endif
}
