#include <QtTest>
#include "services/WeatherService.h"
#include "core/EnvironmentalStateManager.h"
#include "core/Navigation.h"
#include "services/MockServices.h"
#include "services/ScreenSharingService.h"
#include "core/ApplicationManager.h"
#include "core/UserPreferences.h"
#include "core/OverlayController.h"
#include <QTemporaryDir>

class CoreTests : public QObject {
    Q_OBJECT
private slots:
    void initTestCase();
    void environmentBoundaries();
    void configuredEnvironmentBoundaries();
    void weatherResponses();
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
private:
    QTemporaryDir m_settingsDir;
};

void CoreTests::initTestCase() {
    QVERIFY(m_settingsDir.isValid());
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
