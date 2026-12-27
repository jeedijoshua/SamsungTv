#pragma once

#include <QHash>
#include <QElapsedTimer>
#include <QString>
#include <QVariantList>
#include <functional>

// In-memory LAN credentials. No persistence or unauthenticated control.
class LanPairingAuthority final {
public:
    using Clock = std::function<qint64()>;
    explicit LanPairingAuthority(Clock clock = {});
    QString beginPairing();
    QString requestApproval(const QString &pairingToken, const QString &deviceName);
    QString pendingDevice() const { return m_pending.device; }
    QString pendingId() const { return m_pending.id; }
    bool approve(const QString &requestId, bool accepted);
    QString takeApprovedSession(const QString &requestId);
    bool authorize(const QString &sessionToken, const QString &command);
    bool revoke(const QString &sessionToken);
    void clear();
    void expire();
    int activeSessions() const { return m_sessions.size(); }
    QVariantList devices();
    bool revokeDevice(const QString &publicId);
    bool validSession(const QString &sessionToken);
    qint64 pairingExpiresInMs() const;
    static bool allowedCommand(const QString &command);
private:
    struct Pending { QString token, id, device, approvedToken; qint64 expires = 0; };
    struct Session { QString device, publicId; qint64 expires = 0, windowStart = 0; int windowCount = 0; };
    QElapsedTimer m_elapsed;
    Clock m_clock;
    Pending m_pending;
    QHash<QString, Session> m_sessions;
    static QString randomToken();
    static bool constantEquals(const QString &a, const QString &b);
};
