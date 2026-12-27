#include "ServiceRegistry.h"

#include <QDir>

ServiceRegistry::ServiceRegistry(bool developmentMode) : m_developmentMode(developmentMode),
    m_mock(developmentMode ? std::make_shared<MockServices>() : nullptr),
    m_unavailable(std::make_shared<UnavailableServices>()),
    m_system(std::make_shared<HostSystemInfo>()),
    m_network(std::make_shared<HostNetworkService>()),
    m_audio(std::make_shared<HostAudioService>()),
    m_storage(std::make_shared<HostStorageService>()),
    m_files(new LocalFileModel(QDir::homePath())),
    m_media(std::make_shared<LocalMediaService>(QDir::homePath())),
    m_capabilities(new CapabilityService) {
    m_capabilities->set(QStringLiteral("audioControl"), m_audio->canControlVolume() || m_audio->canControlMute()
        ? CapabilityService::Available : CapabilityService::Unavailable,
        m_audio->canControlVolume() || m_audio->canControlMute() ? QStringLiteral("Default host output controls")
        : QStringLiteral("No controllable default output on this host"));
    if (m_files->rootPath().isEmpty())
        m_capabilities->set(QStringLiteral("fileBrowser"), CapabilityService::InitializationFailed, m_files->error());
    // The specialized read-only services are real on both host and Linux builds.
    const std::shared_ptr<IApplicationService> apps = developmentMode ? std::static_pointer_cast<IApplicationService>(m_mock) : std::static_pointer_cast<IApplicationService>(m_unavailable);
    const std::shared_ptr<IAudioService> audio = developmentMode ? std::static_pointer_cast<IAudioService>(m_mock) : std::static_pointer_cast<IAudioService>(m_audio);
    const std::shared_ptr<IDisplayService> display = developmentMode ? std::static_pointer_cast<IDisplayService>(m_mock) : std::static_pointer_cast<IDisplayService>(m_unavailable);
    const std::shared_ptr<INetworkService> network = developmentMode ? std::static_pointer_cast<INetworkService>(m_mock) : std::static_pointer_cast<INetworkService>(m_network);
    const std::shared_ptr<IInputService> inputs = developmentMode ? std::static_pointer_cast<IInputService>(m_mock) : std::static_pointer_cast<IInputService>(m_unavailable);
    const std::shared_ptr<IMediaService> media = developmentMode ? std::static_pointer_cast<IMediaService>(m_mock) : std::static_pointer_cast<IMediaService>(m_media);
    const std::shared_ptr<IStorageService> storage = std::static_pointer_cast<IStorageService>(m_storage);
    const std::shared_ptr<IPowerService> power = developmentMode ? std::static_pointer_cast<IPowerService>(m_mock) : std::static_pointer_cast<IPowerService>(m_unavailable);
    const std::shared_ptr<ISecurityService> security = developmentMode ? std::static_pointer_cast<ISecurityService>(m_mock) : std::static_pointer_cast<ISecurityService>(m_unavailable);
    m_backend.reset(new Backend(apps, audio, display, network, inputs, media, storage, power,
                                security, std::static_pointer_cast<ISystemInfoService>(m_system), developmentMode));
    QObject::connect(m_audio.get(), &HostAudioService::changed, m_backend.get(), &Backend::changed);
}
