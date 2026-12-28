#include "LanPairingAuthority.h"

#include <QRandomGenerator>
#include <QSet>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <utility>

namespace {
bool validName(const QString &name) {
    if (name.isEmpty() || name.size() > 32 || name != name.trimmed()) return false;
    for (QChar c : name)
        if ((c.isSpace() && c != QLatin1Char(' ')) || c.isLowSurrogate() || c.isHighSurrogate() ||
            c.category() == QChar::Other_Control) return false;
    return true;
}
constexpr qint64 deviceLifetime = 90LL * 24 * 60 * 60 * 1000;
}

LanPairingAuthority::LanPairingAuthority(Clock clock, QString storagePath, Clock wallClock)
    : m_clock(std::move(clock)), m_wallClock(std::move(wallClock)), m_storagePath(std::move(storagePath)) {
    if (!m_clock) { m_elapsed.start(); m_clock = [this] { return m_elapsed.elapsed(); }; }
    if (!m_wallClock) m_wallClock = [] { return QDateTime::currentMSecsSinceEpoch(); };
    loadDevices();
}

QString LanPairingAuthority::digest(const QString &credential) {
    return QString::fromLatin1(QCryptographicHash::hash(credential.toLatin1(), QCryptographicHash::Sha256).toHex());
}

void LanPairingAuthority::loadDevices() {
    if (m_storagePath.isEmpty()) return;
    QFile file(m_storagePath);
    if (!file.open(QIODevice::ReadOnly) || file.size() > 8192) return;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    if (!document.isObject() || document.object().value(QStringLiteral("version")).toInt() != 1) return;
    for (const QJsonValue value : document.object().value(QStringLiteral("devices")).toArray()) {
        const QJsonObject item = value.toObject();
        Device device{item.value(QStringLiteral("id")).toString(), item.value(QStringLiteral("name")).toString(),
                      item.value(QStringLiteral("digest")).toString(),
                      qint64(item.value(QStringLiteral("pairedAt")).toDouble()),
                      qint64(item.value(QStringLiteral("lastSeen")).toDouble()),
                      qint64(item.value(QStringLiteral("expiresAt")).toDouble())};
        if (m_devices.size() >= 5 || device.id.size() != 43 || !validName(device.name) ||
            device.digest.size() != 64 || device.expiresAt <= m_wallClock()) continue;
        m_devices.insert(device.id, device);
    }
}

bool LanPairingAuthority::saveDevices() const {
    if (m_storagePath.isEmpty()) return true;
    const QString directory = QFileInfo(m_storagePath).absolutePath();
    if (!QDir().mkpath(directory)) return false;
    QFile::setPermissions(directory, QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
    QJsonArray devices;
    for (const Device &device : m_devices) devices.append(QJsonObject{
        {QStringLiteral("id"), device.id}, {QStringLiteral("name"), device.name},
        {QStringLiteral("digest"), device.digest}, {QStringLiteral("pairedAt"), double(device.pairedAt)},
        {QStringLiteral("lastSeen"), double(device.lastSeen)}, {QStringLiteral("expiresAt"), double(device.expiresAt)}});
    QSaveFile file(m_storagePath);
    if (!file.open(QIODevice::WriteOnly)) return false;
    if (!file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner)) return false;
    const QByteArray payload = QJsonDocument(QJsonObject{{QStringLiteral("version"), 1},
                                                           {QStringLiteral("devices"), devices}}).toJson(QJsonDocument::Compact);
    return file.write(payload) == payload.size() && file.commit();
}

QString LanPairingAuthority::randomToken() {
    quint32 words[8]{};
    QRandomGenerator::system()->fillRange(words, 8);
    return QString::fromLatin1(QByteArray(reinterpret_cast<const char *>(words), sizeof(words))
        .toBase64(QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals));
}

bool LanPairingAuthority::constantEquals(const QString &a, const QString &b) {
    const QByteArray left = a.toUtf8(), right = b.toUtf8();
    if (left.size() != right.size()) return false;
    unsigned char different = 0;
    for (int i = 0; i < left.size(); ++i) different |= static_cast<unsigned char>(left.at(i) ^ right.at(i));
    return different == 0;
}

QString LanPairingAuthority::beginPairing() {
    expire();
    if (m_devices.size() >= 5) return {};
    if (!m_pending.approvedToken.isEmpty()) {
        const QString id = m_sessions.value(m_pending.approvedToken).deviceId;
        m_sessions.remove(m_pending.approvedToken); m_devices.remove(id); saveDevices();
    }
    m_pending = Pending{randomToken(), {}, {}, {}, {}, m_clock() + 60000};
    return m_pending.token;
}

qint64 LanPairingAuthority::pairingExpiresInMs() const {
    return m_pending.expires == 0 ? 0 : qMax<qint64>(0, m_pending.expires - m_clock());
}

QString LanPairingAuthority::requestApproval(const QString &pairingToken, const QString &deviceName, const QString &category) {
    expire();
    const QString cleanName = deviceName.trimmed();
    if (m_pending.token.isEmpty() || m_pending.id.size() || !constantEquals(pairingToken, m_pending.token) ||
        !validName(cleanName)) return {};
    m_pending.id = randomToken();
    m_pending.device = cleanName;
    m_category = category == QStringLiteral("phone") || category == QStringLiteral("tablet") ? category : QStringLiteral("browser device");
    m_pending.token.clear(); // Single use, before on-TV approval.
    return m_pending.id;
}

bool LanPairingAuthority::approve(const QString &requestId, bool accepted) {
    expire();
    if (m_pending.id.isEmpty() || !constantEquals(requestId, m_pending.id) || !m_pending.approvedToken.isEmpty()) return false;
    if (!accepted) { m_declinedId = m_pending.id; m_declinedUntil = m_clock() + 60000; m_pending = Pending{}; return true; }
    if (m_sessions.size() >= 4 || m_devices.size() >= 5) return false;
    const QString credential = randomToken(), id = randomToken();
    const qint64 now = m_wallClock();
    m_devices.insert(id, Device{id, m_pending.device, digest(credential), now, now, now + deviceLifetime});
    if (!saveDevices()) { m_devices.remove(id); return false; }
    const QString session = randomToken();
    m_sessions.insert(session, Session{m_pending.device, id, id, m_clock() + 1800000, m_clock(), 0});
    m_pending.approvedToken = session;
    m_pending.credential = credential;
    m_pending.expires = m_clock() + 30000; // Separate pickup window after TV approval.
    return true;
}

QString LanPairingAuthority::takeApprovedSession(const QString &requestId) {
    return takeApproved(requestId).session;
}

LanPairingAuthority::Approved LanPairingAuthority::takeApproved(const QString &requestId) {
    expire();
    if (m_pending.approvedToken.isEmpty() || !constantEquals(requestId, m_pending.id)) return {};
    const Approved approved{m_pending.approvedToken, m_pending.credential};
    m_pending = Pending{};
    return approved;
}

QString LanPairingAuthority::authenticateDevice(const QString &credential) {
    expire();
    if (credential.size() != 43) return {};
    const QString hashed = digest(credential);
    for (auto it = m_devices.begin(); it != m_devices.end(); ++it) {
        if (!constantEquals(it->digest, hashed)) continue;
        for (auto session = m_sessions.begin(); session != m_sessions.end();)
            if (session->deviceId == it->id) session = m_sessions.erase(session); else ++session;
        if (m_sessions.size() >= 4) return {};
        const QString token = randomToken();
        m_sessions.insert(token, Session{it->name, it->id, it->id, m_clock() + 1800000, m_clock(), 0});
        it->lastSeen = m_wallClock(); saveDevices();
        return token;
    }
    return {};
}

bool LanPairingAuthority::renameDevice(const QString &sessionToken, const QString &name) {
    expire();
    const auto session = m_sessions.constFind(sessionToken);
    if (session == m_sessions.cend() || !validName(name)) return false;
    auto device = m_devices.find(session->deviceId);
    if (device == m_devices.end()) return false;
    const QString old = device->name;
    device->name = name;
    if (!saveDevices()) { device->name = old; return false; }
    return true;
}

bool LanPairingAuthority::forgetDevice(const QString &sessionToken) {
    expire();
    const auto session = m_sessions.constFind(sessionToken);
    return session != m_sessions.cend() && revokeDevice(session->deviceId);
}

bool LanPairingAuthority::forgetCredential(const QString &credential) {
    expire();
    if (credential.size() != 43) return false;
    const QString hashed = digest(credential);
    QString id;
    for (const Device &device : m_devices)
        if (constantEquals(device.digest, hashed)) { id = device.id; break; }
    return !id.isEmpty() && revokeDevice(id);
}

QVariantMap LanPairingAuthority::deviceForSession(const QString &sessionToken) {
    expire();
    const auto session = m_sessions.constFind(sessionToken);
    if (session == m_sessions.cend()) return {};
    const auto device = m_devices.constFind(session->deviceId);
    if (device == m_devices.cend()) return {};
    return {{QStringLiteral("id"), device->id}, {QStringLiteral("name"), device->name},
            {QStringLiteral("pairedAt"), QDateTime::fromMSecsSinceEpoch(device->pairedAt).toString(Qt::ISODate)},
            {QStringLiteral("lastSeen"), QDateTime::fromMSecsSinceEpoch(device->lastSeen).toString(Qt::ISODate)},
            {QStringLiteral("expiresAt"), QDateTime::fromMSecsSinceEpoch(device->expiresAt).toString(Qt::ISODate)}};
}

bool LanPairingAuthority::allowedCommand(const QString &command) {
    static const QSet<QString> allowed = {
        QStringLiteral("up"), QStringLiteral("down"), QStringLiteral("left"), QStringLiteral("right"),
        QStringLiteral("select"), QStringLiteral("back"), QStringLiteral("home"), QStringLiteral("control"),
        QStringLiteral("volumeUp"), QStringLiteral("volumeDown"), QStringLiteral("mute"),
        QStringLiteral("channelUp"), QStringLiteral("channelDown"), QStringLiteral("playPause"),
        QStringLiteral("stop"), QStringLiteral("previous"), QStringLiteral("next"),
        QStringLiteral("seekBack"), QStringLiteral("seekForward"),
        QStringLiteral("inputs"), QStringLiteral("powerRequest")
    };
    return allowed.contains(command);
}

bool LanPairingAuthority::authorize(const QString &sessionToken, const QString &command) {
    expire();
    if (!allowedCommand(command)) return false;
    auto session = m_sessions.find(sessionToken);
    if (session == m_sessions.end()) return false;
    const qint64 now = m_clock();
    if (now - session->windowStart >= 1000) { session->windowStart = now; session->windowCount = 0; }
    if (session->windowCount >= 20) return false;
    ++session->windowCount;
    return true;
}

bool LanPairingAuthority::revoke(const QString &sessionToken) {
    if (!m_pending.approvedToken.isEmpty() && constantEquals(sessionToken, m_pending.approvedToken)) m_pending = Pending{};
    return m_sessions.remove(sessionToken) != 0;
}
bool LanPairingAuthority::validSession(const QString &sessionToken) {
    expire();
    return m_sessions.contains(sessionToken);
}
QVariantList LanPairingAuthority::devices() {
    expire();
    QVariantList result;
    for (const Device &device : m_devices) {
        bool connected = false;
        for (const Session &session : m_sessions) if (session.deviceId == device.id) { connected = true; break; }
        result.append(QVariantMap{{QStringLiteral("id"), device.id}, {QStringLiteral("name"), device.name},
            {QStringLiteral("pairedAt"), QDateTime::fromMSecsSinceEpoch(device.pairedAt).toString(Qt::ISODate)},
            {QStringLiteral("lastSeen"), QDateTime::fromMSecsSinceEpoch(device.lastSeen).toString(Qt::ISODate)},
            {QStringLiteral("expiresAt"), QDateTime::fromMSecsSinceEpoch(device.expiresAt).toString(Qt::ISODate)},
            {QStringLiteral("connected"), connected}});
    }
    return result;
}
bool LanPairingAuthority::revokeDevice(const QString &publicId) {
    expire();
    if (!m_devices.contains(publicId)) return false;
    m_devices.remove(publicId);
    for (auto it = m_sessions.begin(); it != m_sessions.end();)
        if (it->deviceId == publicId) it = m_sessions.erase(it); else ++it;
    return saveDevices();
}
void LanPairingAuthority::clear() { m_pending = Pending{}; m_sessions.clear(); }
void LanPairingAuthority::expire() {
    const qint64 now = m_clock();
    if (m_pending.expires && now >= m_pending.expires) {
        if (!m_pending.approvedToken.isEmpty()) {
            const QString id = m_sessions.value(m_pending.approvedToken).deviceId;
            m_sessions.remove(m_pending.approvedToken); m_devices.remove(id); saveDevices();
        }
        m_pending = Pending{};
    }
    for (auto it = m_sessions.begin(); it != m_sessions.end();)
        if (now >= it->expires) it = m_sessions.erase(it); else ++it;
    bool removed = false;
    for (auto it = m_devices.begin(); it != m_devices.end();)
        if (m_wallClock() >= it->expiresAt) {
            for (auto session = m_sessions.begin(); session != m_sessions.end();)
                if (session->deviceId == it->id) session = m_sessions.erase(session); else ++session;
            it = m_devices.erase(it); removed = true;
        } else ++it;
    if (removed) saveDevices();
}
