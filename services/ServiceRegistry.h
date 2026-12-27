#pragma once

#include <memory>
#include "platform/Backend.h"
#include "HostNetworkService.h"
#include "HostAudioService.h"
#include "HostStorageService.h"
#include "HostSystemInfo.h"
#include "CapabilityService.h"
#include "LocalFileModel.h"
#include "LocalMediaService.h"
#include "MockServices.h"
#include "UnavailableServices.h"

// One owner for long-lived native and platform adapters. Development mocks are opt-in.
class ServiceRegistry final {
public:
    explicit ServiceRegistry(bool developmentMode);
    Backend *backend() const { return m_backend.get(); }
    HostSystemInfo *system() const { return m_system.get(); }
    HostNetworkService *network() const { return m_network.get(); }
    HostAudioService *audio() const { return m_audio.get(); }
    HostStorageService *storage() const { return m_storage.get(); }
    LocalFileModel *files() const { return m_files.get(); }
    LocalMediaService *media() const { return m_media.get(); }
    CapabilityService *capabilities() const { return m_capabilities.get(); }
    bool developmentMode() const { return m_developmentMode; }
private:
    bool m_developmentMode;
    std::shared_ptr<MockServices> m_mock;
    std::shared_ptr<UnavailableServices> m_unavailable;
    std::shared_ptr<HostSystemInfo> m_system;
    std::shared_ptr<HostNetworkService> m_network;
    std::shared_ptr<HostAudioService> m_audio;
    std::shared_ptr<HostStorageService> m_storage;
    std::unique_ptr<LocalFileModel> m_files;
    std::shared_ptr<LocalMediaService> m_media;
    std::unique_ptr<CapabilityService> m_capabilities;
    std::unique_ptr<Backend> m_backend;
};
