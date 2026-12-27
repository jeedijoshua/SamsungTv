#pragma once

#include <QObject>
#include "ServiceInterfaces.h"

// Application commands use the host default output only when its controls are settable.
// Linux remains unavailable until an actual ALSA/vendor interface is verified.
class HostAudioService final : public QObject, public IAudioService {
    Q_OBJECT
    Q_PROPERTY(int volume READ volume NOTIFY changed)
    Q_PROPERTY(bool muted READ muted NOTIFY changed)
    Q_PROPERTY(QString outputName READ outputName NOTIFY changed)
    Q_PROPERTY(bool volumeAvailable READ canControlVolume NOTIFY changed)
    Q_PROPERTY(bool muteAvailable READ canControlMute NOTIFY changed)
public:
    explicit HostAudioService(QObject *parent = nullptr);
    int volume() const override { return m_volume; }
    bool muted() const override { return m_muted; }
    void setVolume(int value) override;
    void setMuted(bool value) override;
    bool canControlVolume() const override { return m_volumeElement >= 0; }
    bool canControlMute() const override { return m_muteElement >= 0; }
    QString outputName() const override { return m_outputName; }
    Q_INVOKABLE void refresh();
signals:
    void changed();
private:
    quint32 m_device = 0;
    int m_volumeElement = -1, m_muteElement = -1;
    int m_volume = 0;
    bool m_muted = false;
    QString m_outputName = QStringLiteral("Unavailable");
};
