#include <QtTest>
#include "services/WeatherService.h"
#include "WeatherTransport.h"
#include "core/EnvironmentalStateManager.h"
#include "core/Navigation.h"
#include "services/MockServices.h"
#include "services/ScreenSharingService.h"
#include "core/ApplicationManager.h"
#include "core/UserPreferences.h"
#include "core/ClockService.h"
#include "core/OverlayController.h"
#include "services/ServiceRegistry.h"
#include "platform/RemoteInput.h"
#include "services/LanPairingAuthority.h"
#include "services/PairingQr.h"
#include "services/LocalMediaService.h"
#include <QTemporaryDir>
#include <QDir>
#include <QFile>
#include <QImage>

class CoreTests : public QObject {
    Q_OBJECT
private slots:
    void initTestCase();
    void environmentBoundaries();
    void configuredEnvironmentBoundaries();
    void weatherResponses();
    void weatherLifecycle();
    void allScreensReachable();
    void focusRestoredAfterBack();
    void directionalBounds();
    void homeClearsHistory();
    void mockInputValidation();
    void mockActionsHaveNoHardwareEffect();
    void applicationRegistryAndLifecycle();
    void screenSharingAuthorization();
    void preferencesPersist();
    void overlayRestoresUnderlyingFocus();
    void clockDateFormattingAndRollover();
    void clockTimezoneAndPreferences();
    void nativeHostFacts();
    void networkSnapshotIsReadOnly();
    void incrementalFileBrowserStaysWithinRoot();
    void localMediaRejectsEscapeAndUnsupportedFiles();
    void productionAdaptersDoNotSimulateHardware();
    void normalizedInputRejectsInvalidAndRepeatActivation();
    void hostAudioIsCapabilityGated();
    void capabilitiesRemainTruthful();
    void pairingRequiresApprovalAndExpires();
    void remoteSessionsEnforceAllowlistAndRateLimit();
    void rememberedDeviceSurvivesRestart();
    void pairingQrHasBoundedPayload();
private:
    QTemporaryDir m_settingsDir;
};

void CoreTests::initTestCase() {
    QVERIFY(m_settingsDir.isValid());
}
void CoreTests::pairingQrHasBoundedPayload() {
    const QByteArray url = "http://192.168.100.100:65535/#abcdefghijklmnopqrstuvwxyz0123456789ABCDEFG";
    const QImage image = pairingQr(url);
    QCOMPARE(image.size(), QSize(246, 246));
    QVERIFY(pairingQr(QByteArray(79, 'x')).isNull());
    const QString output = qEnvironmentVariable("KANTOS_QR_TEST_OUTPUT");
    if (!output.isEmpty()) QVERIFY(image.save(output));
}

void CoreTests::nativeHostFacts() {
    HostSystemInfo system;
    QVERIFY(!system.operatingSystem().isEmpty());
    QVERIFY(!system.cpuArchitecture().isEmpty());
    QVERIFY(system.cpuCores() > 0);
    QVERIFY(system.totalRam() > 0);
    QVERIFY(system.processMemory() > 0);
    QVERIFY(system.uptimeSeconds() >= 0);
    QVERIFY(system.hostKind().contains(QStringLiteral("host")));
    HostStorageService storage;
    QVERIFY(storage.rootCapacity() > 0);
    QVERIFY(storage.rootAvailable() >= 0);
    QVERIFY(storage.rootAvailable() <= storage.rootCapacity());
}

void CoreTests::networkSnapshotIsReadOnly() {
    HostNetworkService network;
    const QString before = network.status();
    QVERIFY(!network.canControlWifi());
    network.setWifiEnabled(true);
    network.refresh();
    QVERIFY(!network.status().isEmpty());
    QVERIFY(!network.wifiEnabled());
    QVERIFY(!before.isEmpty());
    for (const QVariant &item : network.interfaces()) {
        const QVariantMap entry = item.toMap();
        QVERIFY(!entry.value(QStringLiteral("id")).toString().isEmpty());
    }
}

void CoreTests::localMediaRejectsEscapeAndUnsupportedFiles() {
    QTemporaryDir home;
    QTemporaryDir outside;
    QVERIFY(home.isValid()); QVERIFY(outside.isValid());
    LocalMediaService media(home.path());
    const QString outsidePath = outside.filePath(QStringLiteral("outside.png"));
    QImage image(2, 2, QImage::Format_ARGB32); image.fill(Qt::red);
    QVERIFY(image.save(outsidePath));
    QVERIFY(!media.openFile(outsidePath));
    QVERIFY(media.error().contains(QStringLiteral("outside")));
    const QString textPath = home.filePath(QStringLiteral("readme.txt"));
    QFile textFile(textPath); QVERIFY(textFile.open(QIODevice::WriteOnly)); textFile.write("hello"); textFile.close();
    QVERIFY(!media.openFile(textPath));
    QVERIFY(media.error().contains(QStringLiteral("Unsupported")));
    const QString imagePath = home.filePath(QStringLiteral("photo.png"));
    QVERIFY(image.save(imagePath));
    const quint64 initialSession = media.sessionSerial();
    QVERIFY(media.openFile(imagePath));
    QVERIFY(media.sessionSerial() > initialSession);
    QCOMPARE(media.kind(), QStringLiteral("image"));
    QCOMPARE(media.state(), QStringLiteral("Viewing image"));
    media.setVolume(37);
    QCOMPARE(media.volume(), 37);
    media.adjustVolume(200);
    QCOMPARE(media.volume(), 100);
    media.adjustVolume(-200);
    QCOMPARE(media.volume(), 0);
    media.toggleMute();
    QVERIFY(media.muted());
    media.toggleMute();
    QVERIFY(!media.muted());
    for (int i = 0; i < 20; ++i) {
        const quint64 previousSession = media.sessionSerial();
        QVERIFY(media.openFile(imagePath));
        QVERIFY(media.sessionSerial() > previousSession);
        media.stop();
        QVERIFY(media.sessionSerial() > previousSession + 1);
        QCOMPARE(media.videoFrames(), 0);
    }
    media.stop();
    QVERIFY(media.source().isEmpty());
}

void CoreTests::incrementalFileBrowserStaysWithinRoot() {
    QTemporaryDir root;
    QTemporaryDir outside;
    QVERIFY(root.isValid() && outside.isValid());
    QVERIFY(QDir(root.path()).mkdir(QStringLiteral("folder")));
    for (int i = 0; i < 50; ++i) {
        QFile file(root.filePath(QStringLiteral("item%1.txt").arg(i)));
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write("x"), qint64(1));
    }
    LocalFileModel browser(root.path());
    QCOMPARE(browser.count(), 0);
    QVERIFY(browser.hasMore());
    browser.loadNextBatch();
    QVERIFY(browser.count() > 0 && browser.count() <= 32);
    while (browser.hasMore()) browser.loadNextBatch();
    QCOMPARE(browser.count(), 51);
    QVERIFY(!browser.openDirectory(outside.path()));
    QCOMPARE(browser.directory(), QFileInfo(root.path()).canonicalFilePath());
    QVERIFY(!browser.goUp());
    QVERIFY(browser.openDirectory(root.filePath(QStringLiteral("folder"))));
    QCOMPARE(browser.count(), 0);
    QVERIFY(browser.goUp());
}

void CoreTests::productionAdaptersDoNotSimulateHardware() {
    ServiceRegistry production(false);
    QVERIFY(!production.developmentMode());
    QVERIFY(!production.backend()->wifiControlAvailable());
    production.backend()->toggleWifi();
    QVERIFY(production.backend()->message().contains(QStringLiteral("unavailable")));
    production.backend()->selectInput(QStringLiteral("HDMI 1"));
    QCOMPARE(production.backend()->input(), QStringLiteral("Unavailable"));
    ServiceRegistry development(true);
    QVERIFY(development.backend()->wifiControlAvailable());
}

void CoreTests::normalizedInputRejectsInvalidAndRepeatActivation() {
    RemoteInput input;
    QSignalSpy actions(&input, &RemoteInput::action);
    QVERIFY(!input.submit(RemoteInput::Source::Keyboard, QStringLiteral("shell")));
    QVERIFY(input.submit(RemoteInput::Source::Keyboard, QStringLiteral("select")));
    QVERIFY(!input.submit(RemoteInput::Source::Keyboard, QStringLiteral("select"), true));
    QVERIFY(input.submit(RemoteInput::Source::Keyboard, QStringLiteral("left")));
    QVERIFY(!input.submit(RemoteInput::Source::Keyboard, QStringLiteral("left"), true));
    QVERIFY(input.submit(RemoteInput::Source::AuthenticatedLan, QStringLiteral("home")));
    QCOMPARE(actions.size(), 3);
    QCOMPARE(actions.at(0).at(0).toString(), QStringLiteral("select"));
}

void CoreTests::hostAudioIsCapabilityGated() {
    HostAudioService audio;
    QVERIFY(!audio.outputName().isEmpty());
    if (audio.canControlVolume()) QVERIFY(audio.volume() >= 0 && audio.volume() <= 100);
    // Do not modify the development Mac's output during automated tests.
    ServiceRegistry production(false);
    QCOMPARE(production.backend()->audioOutput(), production.audio()->outputName());
    QCOMPARE(production.backend()->audioControlAvailable(), production.audio()->canControlVolume());
}

void CoreTests::capabilitiesRemainTruthful() {
    ServiceRegistry production(false);
    auto *caps = production.capabilities();
    QVERIFY(caps->count() >= 13);
    QCOMPARE(caps->stateFor(QStringLiteral("systemInfo")), int(CapabilityService::Available));
    QCOMPARE(caps->stateFor(QStringLiteral("hdmiInput")), int(CapabilityService::HardwareVerificationRequired));
    QCOMPARE(caps->stateFor(QStringLiteral("phoneRemote")), int(CapabilityService::Unavailable));
    QVERIFY(!caps->reasonFor(QStringLiteral("hdmiInput")).isEmpty());
    caps->set(QStringLiteral("localMedia"), CapabilityService::InitializationFailed, QStringLiteral("Decoder failed"));
    QCOMPARE(caps->stateFor(QStringLiteral("localMedia")), int(CapabilityService::InitializationFailed));
}

void CoreTests::pairingRequiresApprovalAndExpires() {
    qint64 now = 1000;
    LanPairingAuthority pairing([&now] { return now; });
    const QString first = pairing.beginPairing();
    QVERIFY(first.size() >= 40);
    QVERIFY(pairing.requestApproval(QStringLiteral("invalid"), QStringLiteral("Phone")).isEmpty());
    const QString id = pairing.requestApproval(first, QStringLiteral("Living room phone"));
    QVERIFY(!id.isEmpty());
    QVERIFY(pairing.pairingExpiresInMs() > 0);
    QVERIFY(pairing.requestApproval(first, QStringLiteral("Second phone")).isEmpty());
    QVERIFY(pairing.takeApprovedSession(id).isEmpty());
    QVERIFY(!pairing.approve(QStringLiteral("wrong"), true));
    now += 59000;
    QVERIFY(pairing.approve(id, true));
    QVERIFY(pairing.pairingExpiresInMs() >= 29000);
    now += 2000; // Past the original code deadline, still within pickup window.
    const QString session = pairing.takeApprovedSession(id);
    QVERIFY(!session.isEmpty());
    QVERIFY(pairing.takeApprovedSession(id).isEmpty());
    QVERIFY(pairing.authorize(session, QStringLiteral("home")));
    const QVariantList devices = pairing.devices();
    QCOMPARE(devices.size(), 1);
    QVERIFY(!devices.first().toMap().value(QStringLiteral("id")).toString().isEmpty());
    QCOMPARE(devices.first().toMap().value(QStringLiteral("name")).toString(), QStringLiteral("Living room phone"));
    now += 1800001;
    QVERIFY(!pairing.authorize(session, QStringLiteral("home")));
    const QString second = pairing.beginPairing();
    QVERIFY(second != first);
    now += 60001;
    QVERIFY(pairing.requestApproval(second, QStringLiteral("Phone")).isEmpty());
}

void CoreTests::remoteSessionsEnforceAllowlistAndRateLimit() {
    qint64 now = 1000;
    LanPairingAuthority pairing([&now] { return now; });
    const QString token = pairing.beginPairing();
    QVERIFY(pairing.requestApproval(token, QStringLiteral("bad\nname")).isEmpty());
    const QString id = pairing.requestApproval(token, QStringLiteral("Phone"));
    QVERIFY(pairing.approve(id, true));
    const QString session = pairing.takeApprovedSession(id);
    QVERIFY(!pairing.authorize(QStringLiteral("invalid"), QStringLiteral("home")));
    QVERIFY(!pairing.authorize(session, QStringLiteral("shell")));
    QVERIFY(pairing.authorize(session, QStringLiteral("seekBack")));
    for (int i = 0; i < 19; ++i) QVERIFY(pairing.authorize(session, QStringLiteral("left")));
    QVERIFY(!pairing.authorize(session, QStringLiteral("left")));
    now += 1000;
    QVERIFY(pairing.authorize(session, QStringLiteral("left")));
    QVERIFY(pairing.revoke(session));
    QVERIFY(!pairing.authorize(session, QStringLiteral("left")));
    const QString second = pairing.beginPairing();
    const QString secondId = pairing.requestApproval(second, QStringLiteral("Second"));
    QVERIFY(pairing.approve(secondId, true));
    const QString secondSession = pairing.takeApprovedSession(secondId);
    QString publicId;
    for (const QVariant &item : pairing.devices())
        if (item.toMap().value(QStringLiteral("name")).toString() == QStringLiteral("Second"))
            publicId = item.toMap().value(QStringLiteral("id")).toString();
    QVERIFY(!publicId.isEmpty());
    QVERIFY(pairing.revokeDevice(publicId));
    QVERIFY(!pairing.validSession(secondSession));
}

void CoreTests::rememberedDeviceSurvivesRestart() {
    qint64 monotonic = 1000, wall = 1780000000000LL;
    const QString path = m_settingsDir.filePath("remembered-devices.json");
    QString credential, deviceId;
    {
        LanPairingAuthority first([&] { return monotonic; }, path, [&] { return wall; });
        const QString token = first.beginPairing();
        const QString request = first.requestApproval(token, QStringLiteral("Living room phone"));
        QVERIFY(first.approve(request, true));
        const auto approved = first.takeApproved(request);
        QVERIFY(!approved.session.isEmpty());
        QVERIFY(approved.deviceCredential.size() >= 40);
        credential = approved.deviceCredential;
        deviceId = first.devices().first().toMap().value(QStringLiteral("id")).toString();
        QVERIFY(first.validSession(approved.session));
    }
    QFile saved(path); QVERIFY(saved.open(QIODevice::ReadOnly));
    const QByteArray bytes = saved.readAll();
    QVERIFY(!bytes.contains(credential.toLatin1()));
    QVERIFY(!(saved.permissions() & (QFileDevice::ReadGroup | QFileDevice::ReadOther)));
    LanPairingAuthority restored([&] { return monotonic; }, path, [&] { return wall; });
    QVERIFY(restored.authenticateDevice(QStringLiteral("wrong")).isEmpty());
    const QString session = restored.authenticateDevice(credential);
    QVERIFY(!session.isEmpty());
    QVERIFY(restored.authorize(session, QStringLiteral("home")));
    QVERIFY(restored.renameDevice(session, QStringLiteral("Family iPhone")));
    QCOMPARE(restored.devices().first().toMap().value(QStringLiteral("name")).toString(), QStringLiteral("Family iPhone"));
    QVERIFY(restored.revoke(session)); // Disconnect keeps the device authorization.
    QVERIFY(!restored.validSession(session));
    const QString reconnected = restored.authenticateDevice(credential);
    QVERIFY(!reconnected.isEmpty());
    QVERIFY(restored.revokeDevice(deviceId));
    QVERIFY(!restored.validSession(reconnected));
    QVERIFY(restored.authenticateDevice(credential).isEmpty());
    LanPairingAuthority afterRevoke([&] { return monotonic; }, path, [&] { return wall; });
    QVERIFY(afterRevoke.authenticateDevice(credential).isEmpty());
    const QString second = afterRevoke.beginPairing();
    const QString secondRequest = afterRevoke.requestApproval(second, QStringLiteral("Second phone"));
    QVERIFY(afterRevoke.approve(secondRequest, true));
    const auto secondApproved = afterRevoke.takeApproved(secondRequest);
    wall += 91LL * 24 * 60 * 60 * 1000;
    QVERIFY(afterRevoke.authenticateDevice(secondApproved.deviceCredential).isEmpty());
}

void CoreTests::allScreensReachable() {
    Navigation nav;
    const QStringList screens = {"home", "applications", "inputs", "media", "quickSettings", "settings",
                                 "network", "picture", "sound", "storage", "system", "security", "power"};
    for (const auto &screen : screens) { QVERIFY(nav.validScreen(screen)); nav.go(screen); QCOMPARE(nav.screen(), screen); }
    nav.go("invalid"); QCOMPARE(nav.screen(), QString("power"));
}
void CoreTests::focusRestoredAfterBack() {
    Navigation nav; nav.home(); nav.setIndex(3, 6); nav.go("settings"); nav.setIndex(5, 8);
    nav.back(); QCOMPARE(nav.screen(), QString("home")); QCOMPARE(nav.index(), 3);
    nav.go("settings"); QCOMPARE(nav.index(), 5);
}
void CoreTests::directionalBounds() {
    Navigation nav; nav.home(); nav.move("left", 5, 2); QCOMPARE(nav.index(), 0);
    nav.move("down", 5, 2); QCOMPARE(nav.index(), 2);
    nav.move("down", 5, 2); QCOMPARE(nav.index(), 4);
    nav.move("right", 5, 2); QCOMPARE(nav.index(), 4);
    nav.setIndex(99, 5); QCOMPARE(nav.index(), 4);
}
void CoreTests::homeClearsHistory() {
    Navigation nav; nav.home(); nav.go("settings"); nav.home(); nav.back(); QCOMPARE(nav.screen(), QString("home"));
}
void CoreTests::mockInputValidation() {
    MockServices mock; mock.select("HDMI 1"); QCOMPARE(mock.selected(), QString("HDMI 1"));
    mock.select("invalid"); QCOMPARE(mock.selected(), QString("HDMI 1"));
    mock.setVolume(900); QCOMPARE(mock.volume(), 100);
    mock.setPictureMode("invalid"); QCOMPARE(mock.pictureMode(), QString("Cinema"));
}
void CoreTests::mockActionsHaveNoHardwareEffect() {
    MockServices mock;
    QVERIFY(mock.request("Power off").contains("simulated"));
    QVERIFY(mock.launch("Media").contains("demo"));
    QVERIFY(mock.open("Nature reel").contains("demo"));
    QVERIFY(!mock.telemetryEnabled());
}
void CoreTests::applicationRegistryAndLifecycle() {
    const QString file = m_settingsDir.filePath("applications.ini");
    ApplicationManager manager(nullptr, file);
    QCOMPARE(manager.applications().size(), 12);
    QCOMPARE(manager.applications().first().toMap().value("id").toString(), QString("netflix"));
    QCOMPARE(manager.applications().at(5).toMap().value("id").toString(), QString("photos"));
    QCOMPARE(manager.launch("netflix"), QString());
    QVERIFY(manager.message().contains("unavailable"));
    QCOMPARE(manager.launch("nonexistent"), QString());
    QCOMPARE(manager.launch("sharing"), QString("sharing"));
    QCOMPARE(manager.recent().size(), 1);
    QVERIFY(manager.move("netflix", 1));
    QVERIFY(!manager.move("nonexistent", 1));
    ApplicationManager restored(nullptr, file);
    QCOMPARE(restored.applications().at(1).toMap().value("id").toString(), QString("netflix"));
    QCOMPARE(restored.recent().first().toMap().value("id").toString(), QString("sharing"));
    QCOMPARE(restored.launch(QStringLiteral("files")), QStringLiteral("files"));
}
void CoreTests::screenSharingAuthorization() {
    ScreenSharingService sharing;
    QCOMPARE(sharing.state(), SharingState::Disabled);
    QVERIFY(!sharing.requestConnection("Device"));
    QVERIFY(!sharing.setReceiverName("bad\nname"));
    QVERIFY(sharing.setReceiverName("Living Room"));
    QVERIFY(sharing.enableDemo());
    QCOMPARE(sharing.state(), SharingState::Discoverable);
    QVERIFY(!sharing.requestConnection(""));
    QVERIFY(sharing.requestConnection("Demo device"));
    QCOMPARE(sharing.state(), SharingState::AwaitingAuthorization);
    QVERIFY(sharing.authorize(false));
    QCOMPARE(sharing.state(), SharingState::Discoverable);
    QVERIFY(sharing.requestConnection("Demo device"));
    QVERIFY(sharing.authorize(true));
    QCOMPARE(sharing.state(), SharingState::Connected);
    sharing.disconnect(); QCOMPARE(sharing.state(), SharingState::Discoverable);
    sharing.fail("Decoder unavailable"); QCOMPARE(sharing.state(), SharingState::Error);
    QVERIFY(sharing.errorMessage().contains("Decoder"));
    sharing.disable(); QCOMPARE(sharing.state(), SharingState::Disabled);
    QVERIFY(!sharing.discoverable());
}
void CoreTests::preferencesPersist() {
    const QString file = m_settingsDir.filePath("preferences.ini");
    UserPreferences preferences(nullptr, file);
    QVERIFY(!preferences.reducedMotion());
    preferences.setReducedMotion(true);
    UserPreferences restored(nullptr, file);
    QVERIFY(restored.reducedMotion());
    preferences.setGraphicsQuality(0);
    preferences.setWallpaper(1);
    QCOMPARE(restored.graphicsQuality(), 0);
    QCOMPARE(restored.wallpaper(), 1);
    preferences.setGraphicsQuality(99);
    QCOMPARE(preferences.graphicsQuality(), 0);
    QVERIFY(!restored.videoRequested());
    preferences.setAnimatedWallpaper(true);
    preferences.setReducedMotion(false);
    preferences.setGraphicsQuality(2);
    QVERIFY(restored.videoRequested());
    preferences.setReducedMotion(true);
    QVERIFY(!restored.videoRequested());
    preferences.setReducedMotion(false);
    preferences.setAnimatedWallpaper(false);
    QVERIFY(!restored.videoRequested());
    preferences.setAnimatedWallpaper(true);
    preferences.setTimeFormat(1);
    preferences.setDateFormat(2);
    QCOMPARE(restored.timeFormat(), 1);
    QCOMPARE(restored.dateFormat(), 2);
    preferences.setTimeFormat(9);
    QCOMPARE(restored.timeFormat(), 1);
}
void CoreTests::clockDateFormattingAndRollover() {
    const QLocale locale(QLocale::English, QLocale::UnitedKingdom);
    const QTimeZone zone("Europe/London");
    QDateTime now(QDate(2026, 12, 26), QTime(23, 59), zone);
    UserPreferences preferences(nullptr, m_settingsDir.filePath("clock-format.ini"));
    preferences.setTimeFormat(2);
    ClockService clock(&preferences, nullptr, [&] { return now; }, [locale] { return locale; });
    QCOMPARE(clock.timeText(), QString("23:59"));
    QCOMPARE(clock.dateText(), QString("Saturday, 26 December"));
    now = now.addSecs(60);
    clock.refresh();
    QCOMPARE(clock.timeText(), QString("00:00"));
    QCOMPARE(clock.dateText(), QString("Sunday, 27 December"));
    preferences.setTimeFormat(1);
    QVERIFY(clock.timeText().contains("12:00"));
    preferences.setDateFormat(2);
    QVERIFY(clock.dateText().contains("2026"));
}
void CoreTests::clockTimezoneAndPreferences() {
    const qint64 epoch = QDateTime(QDate(2026, 12, 26), QTime(19, 47), QTimeZone("Asia/Kolkata")).toSecsSinceEpoch();
    QTimeZone zone("Asia/Kolkata");
    UserPreferences preferences(nullptr, m_settingsDir.filePath("clock-zone.ini"));
    preferences.setTimeFormat(2);
    ClockService clock(&preferences, nullptr,
                       [&] { return QDateTime::fromSecsSinceEpoch(epoch, zone); },
                       [] { return QLocale(QLocale::English, QLocale::India); });
    QCOMPARE(clock.timeText(), QString("19:47"));
    QCOMPARE(clock.dateText(), QString("Saturday, 26 December"));
    zone = QTimeZone("UTC");
    clock.refresh();
    QCOMPARE(clock.timeText(), QString("14:17"));
    QCOMPARE(clock.timezoneText(), QString("UTC"));
}
void CoreTests::overlayRestoresUnderlyingFocus() {
    Navigation nav; nav.home(); nav.setIndex(8, 12);
    OverlayController overlay;
    overlay.show(); overlay.move(1, 9); overlay.move(1, 9);
    QCOMPARE(overlay.index(), 2);
    QCOMPARE(nav.screen(), QString("home")); QCOMPARE(nav.index(), 8);
    overlay.hide(); overlay.show(); overlay.hide(); overlay.show();
    QCOMPARE(overlay.index(), 0);
    QCOMPARE(nav.index(), 8);
    overlay.move(99, 9); QCOMPARE(overlay.index(), 8);
}
void CoreTests::environmentBoundaries() {
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(5,29)), QString("Night"));
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(5,30)), QString("Morning"));
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(8,0)), QString("Day"));
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(17,30)), QString("Evening"));
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(19,30)), QString("Night"));
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(0,0)), QString("Night"));
}
void CoreTests::configuredEnvironmentBoundaries() {
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(6, 0), 360, 540, 1080, 1200), QString("Morning"));
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(8, 59), 360, 540, 1080, 1200), QString("Morning"));
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(9, 0), 360, 540, 1080, 1200), QString("Day"));
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(18, 0), 360, 540, 1080, 1200), QString("Evening"));
    QCOMPARE(EnvironmentalStateManager::scheduled(QTime(20, 0), 360, 540, 1080, 1200), QString("Night"));
}
QTEST_GUILESS_MAIN(CoreTests)
void CoreTests::weatherLifecycle() {
    const auto file = m_settingsDir.filePath("weather.ini");
    qint64 now = 100000;
    WeatherTransport transport;
    WeatherService service(nullptr, file, &transport, [&] { return now; }, 20);
    EnvironmentalStateManager environment(nullptr, m_settingsDir.filePath("weather-environment.ini"));
    connect(&service, &WeatherService::changed, &environment, [&] { environment.setWeatherRain(service.raining()); });
    service.setEnabled(true);
    QTRY_VERIFY(service.raining());
    QCOMPARE(environment.atmosphere(), QString("Rain"));
    QCOMPARE(transport.requests, 1);
    service.refresh(); QCOMPARE(transport.requests, 1);
    WeatherService restored(nullptr, file, &transport, [&] { return now; }, 20);
    QVERIFY(restored.enabled()); QVERIFY(restored.raining());
    now += 3601; transport.stalled = true; service.refresh();
    QTRY_VERIFY(service.status().startsWith("Offline"));
    QVERIFY(service.raining());
    now += 3600; QVERIFY(!service.raining());
    transport.stalled = false; transport.response = "invalid"; service.refresh();
    QTest::qWait(30); QVERIFY(!service.raining());
    transport.response = R"({"current":{"rain":1,"showers":0}})"; service.refresh();
    QTRY_VERIFY(service.raining());
    now += 3601; transport.response = R"({"current":{"rain":0,"showers":0}})"; service.refresh();
    QTRY_VERIFY(!service.raining());
    QCOMPARE(environment.atmosphere(), EnvironmentalStateManager::scheduled(QTime::currentTime()));
    service.setLocation(12.3, 45.6);
    QCOMPARE(restored.latitude(), 12.3); QCOMPARE(restored.longitude(), 45.6);
    service.setEnabled(false); QVERIFY(!restored.enabled());
}
void CoreTests::weatherResponses() {
    bool rain = false;
    QVERIFY(WeatherService::parse(R"({"current":{"rain":1.2,"showers":0}})", rain));
    QVERIFY(rain);
    QVERIFY(WeatherService::parse(R"({"current":{"rain":0,"showers":0}})", rain));
    QVERIFY(!rain);
    QVERIFY(!WeatherService::parse("{}", rain));
    QVERIFY(!WeatherService::parse(R"({"current":{"rain":-1,"showers":0}})", rain));
    QVERIFY(!WeatherService::parse(QByteArray(17000, 'x'), rain));
}
#include "CoreTests.moc"
