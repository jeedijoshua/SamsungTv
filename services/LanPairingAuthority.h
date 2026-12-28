#pragma once

#include <QHash>
#include <QElapsedTimer>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include <functional>

// In-memory LAN credentials. No persistence or unauthenticated control.
class LanPairingAuthority final {
public:
    using Clock = std::function<qint64()>;
    explicit LanPairingAuthority(Clock clock = {}, QString storagePath = {}, Clock wallClock = {});
    struct Approved { QString session, deviceCredential; };
    QString beginPairing();
    QString requestApproval(const QString &pairingToken, const QString &deviceName, const QString &category = {});
    QString pendingCategory() const { return m_category; }
    QString pendingDevice() const { return m_pending.device; }
    bool wasDeclined(const QString &id) const { return !id.isEmpty() && id == m_declinedId && m_clock() < m_declinedUntil; }
    bool awaitingApproval() const { return !m_pending.id.isEmpty() && m_pending.approvedToken.isEmpty() && pairingExpiresInMs() > 0; }
    QString pendingId() const { return m_pending.id; }
    bool approve(const QString &requestId, bool accepted);
    QString takeApprovedSession(const QString &requestId);
    Approved takeApproved(const QString &requestId);
    QString authenticateDevice(const QString &credential);
    bool renameDevice(const QString &sessionToken, const QString &name);
    bool forgetDevice(const QString &sessionToken);
    bool forgetCredential(const QString &credential);
    QVariantMap deviceForSession(const QString &sessionToken);
    bool authorize(const QString &sessionToken, const QString &command);
    bool revoke(const QString &sessionToken);
    void clear();
    void expire();
    int activeSessions() const { return m_sessions.size(); }
    int rememberedCount() const { return m_devices.size(); }
    QVariantList devices();
    bool revokeDevice(const QString &publicId);
    bool validSession(const QString &sessionToken);
    qint64 pairingExpiresInMs() const;
    static bool allowedCommand(const QString &command);
private:
    struct Pending { QString token, id, device, approvedToken, credential; qint64 expires = 0; };
    struct Session { QString device, publicId, deviceId; qint64 expires = 0, windowStart = 0; int windowCount = 0; };
    struct Device { QString id, name, digest; qint64 pairedAt = 0, lastSeen = 0, expiresAt = 0; };
    QElapsedTimer m_elapsed;
    Clock m_clock;
    Clock m_wallClock;
    QString m_storagePath;
    Pending m_pending;
    QString m_category;
    QString m_declinedId;
    qint64 m_declinedUntil = 0;
    QHash<QString, Session> m_sessions;
    QHash<QString, Device> m_devices;
    static QString randomToken();
    static bool constantEquals(const QString &a, const QString &b);
    static QString digest(const QString &credential);
    void loadDevices();
    bool saveDevices() const;
};
