#include "HostAudioService.h"

#include <QtGlobal>
#ifdef Q_OS_MACOS
#include <CoreAudio/CoreAudio.h>
#include <CoreFoundation/CoreFoundation.h>

namespace {
int settableElement(AudioDeviceID device, AudioObjectPropertySelector selector) {
    for (UInt32 element : {UInt32(0), UInt32(1)}) {
        const AudioObjectPropertyAddress address{selector, kAudioDevicePropertyScopeOutput, element};
        Boolean settable = false;
        if (AudioObjectHasProperty(device, &address) &&
            AudioObjectIsPropertySettable(device, &address, &settable) == noErr && settable) return int(element);
    }
    return -1;
}
}
#endif

HostAudioService::HostAudioService(QObject *parent) : QObject(parent) { refresh(); }

void HostAudioService::refresh() {
    m_device = 0; m_volumeElement = m_muteElement = -1;
    m_outputName = QStringLiteral("Unavailable");
#ifdef Q_OS_MACOS
    AudioObjectPropertyAddress deviceAddress{kAudioHardwarePropertyDefaultOutputDevice,
                                             kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};
    AudioDeviceID device = kAudioObjectUnknown; UInt32 size = sizeof(device);
    if (AudioObjectGetPropertyData(kAudioObjectSystemObject, &deviceAddress, 0, nullptr, &size, &device) == noErr &&
        device != kAudioObjectUnknown) {
        m_device = device;
        AudioObjectPropertyAddress nameAddress{kAudioObjectPropertyName,
                                               kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};
        CFStringRef name = nullptr; size = sizeof(name);
        if (AudioObjectGetPropertyData(device, &nameAddress, 0, nullptr, &size, &name) == noErr && name) {
            char utf8[256]{};
            if (CFStringGetCString(name, utf8, sizeof(utf8), kCFStringEncodingUTF8)) m_outputName = QString::fromUtf8(utf8);
            CFRelease(name);
        }
        m_volumeElement = settableElement(device, kAudioDevicePropertyVolumeScalar);
        if (m_volumeElement >= 0) {
            AudioObjectPropertyAddress address{kAudioDevicePropertyVolumeScalar, kAudioDevicePropertyScopeOutput, UInt32(m_volumeElement)};
            Float32 scalar = 0; size = sizeof(scalar);
            if (AudioObjectGetPropertyData(device, &address, 0, nullptr, &size, &scalar) == noErr)
                m_volume = qBound(0, qRound(scalar * 100), 100);
            else m_volumeElement = -1;
        }
        m_muteElement = settableElement(device, kAudioDevicePropertyMute);
        if (m_muteElement >= 0) {
            AudioObjectPropertyAddress address{kAudioDevicePropertyMute, kAudioDevicePropertyScopeOutput, UInt32(m_muteElement)};
            UInt32 muted = 0; size = sizeof(muted);
            if (AudioObjectGetPropertyData(device, &address, 0, nullptr, &size, &muted) == noErr) m_muted = muted != 0;
            else m_muteElement = -1;
        }
    }
#endif
    emit changed();
}

void HostAudioService::setVolume(int value) {
#ifdef Q_OS_MACOS
    if (!canControlVolume()) return;
    const Float32 scalar = Float32(qBound(0, value, 100)) / 100.0f;
    AudioObjectPropertyAddress address{kAudioDevicePropertyVolumeScalar, kAudioDevicePropertyScopeOutput, UInt32(m_volumeElement)};
    if (AudioObjectSetPropertyData(m_device, &address, 0, nullptr, sizeof(scalar), &scalar) != noErr) { refresh(); return; }
    if (m_volumeElement == 1) {
        address.mElement = 2;
        if (AudioObjectHasProperty(m_device, &address))
            AudioObjectSetPropertyData(m_device, &address, 0, nullptr, sizeof(scalar), &scalar);
    }
    refresh();
#else
    Q_UNUSED(value)
#endif
}

void HostAudioService::setMuted(bool value) {
#ifdef Q_OS_MACOS
    if (!canControlMute()) return;
    const UInt32 muted = value ? 1 : 0;
    AudioObjectPropertyAddress address{kAudioDevicePropertyMute, kAudioDevicePropertyScopeOutput, UInt32(m_muteElement)};
    if (AudioObjectSetPropertyData(m_device, &address, 0, nullptr, sizeof(muted), &muted) != noErr) { refresh(); return; }
    refresh();
#else
    Q_UNUSED(value)
#endif
}
