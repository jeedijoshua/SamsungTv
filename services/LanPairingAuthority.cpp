#include "LanPairingAuthority.h"

#include <QRandomGenerator>
#include <QSet>
#include <utility>

LanPairingAuthority::LanPairingAuthority(Clock clock) : m_clock(std::move(clock)) {
    if (!m_clock) { m_elapsed.start(); m_clock = [this] { return m_elapsed.elapsed(); }; }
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
    if (!m_pending.approvedToken.isEmpty()) m_sessions.remove(m_pending.approvedToken);
    m_pending = Pending{randomToken(), QString(), QString(), QString(), m_clock() + 60000};
    return m_pending.token;
}

qint64 LanPairingAuthority::pairingExpiresInMs() const {
    return m_pending.expires == 0 ? 0 : qMax<qint64>(0, m_pending.expires - m_clock());
}

QString LanPairingAuthority::requestApproval(const QString &pairingToken, const QString &deviceName) {
    expire();
    const QString cleanName = deviceName.trimmed();
    if (m_pending.token.isEmpty() || m_pending.id.size() || !constantEquals(pairingToken, m_pending.token) ||
        cleanName.isEmpty() || cleanName.size() > 32) return {};
    for (QChar c : cleanName)
        if ((c.isSpace() && c != QLatin1Char(' ')) || c.isLowSurrogate() || c.isHighSurrogate() ||
            c.category() == QChar::Other_Control) return {};
    m_pending.id = randomToken();
    m_pending.device = cleanName;
    m_pending.token.clear(); // Single use, before on-TV approval.
    return m_pending.id;
}

bool LanPairingAuthority::approve(const QString &requestId, bool accepted) {
    expire();
    if (m_pending.id.isEmpty() || !constantEquals(requestId, m_pending.id) || !m_pending.approvedToken.isEmpty()) return false;
    if (!accepted) { m_pending = Pending{}; return true; }
    if (m_sessions.size() >= 4) return false;
    const QString session = randomToken();
    m_sessions.insert(session, Session{m_pending.device, randomToken(), m_clock() + 1800000, m_clock(), 0});
    m_pending.approvedToken = session;
    m_pending.expires = m_clock() + 30000; // Separate pickup window after TV approval.
    return true;
}

QString LanPairingAuthority::takeApprovedSession(const QString &requestId) {
    expire();
    if (m_pending.approvedToken.isEmpty() || !constantEquals(requestId, m_pending.id)) return {};
    const QString session = m_pending.approvedToken;
    m_pending = Pending{};
    return session;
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
    for (auto it = m_sessions.cbegin(); it != m_sessions.cend(); ++it)
        result.append(QVariantMap{{QStringLiteral("id"), it->publicId}, {QStringLiteral("name"), it->device}});
    return result;
}
bool LanPairingAuthority::revokeDevice(const QString &publicId) {
    expire();
    for (auto it = m_sessions.begin(); it != m_sessions.end(); ++it) {
        if (constantEquals(it->publicId, publicId)) { m_sessions.erase(it); return true; }
    }
    return false;
}
void LanPairingAuthority::clear() { m_pending = Pending{}; m_sessions.clear(); }
void LanPairingAuthority::expire() {
    const qint64 now = m_clock();
    if (m_pending.expires && now >= m_pending.expires) {
        if (!m_pending.approvedToken.isEmpty()) m_sessions.remove(m_pending.approvedToken);
        m_pending = Pending{};
    }
    for (auto it = m_sessions.begin(); it != m_sessions.end();)
        if (now >= it->expires) it = m_sessions.erase(it); else ++it;
}
