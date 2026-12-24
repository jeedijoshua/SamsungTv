#include <QtTest>
#include "core/Navigation.h"
#include "services/MockServices.h"

class CoreTests : public QObject {
    Q_OBJECT
private slots:
    void allScreensReachable();
    void focusRestoredAfterBack();
    void directionalBounds();
    void homeClearsHistory();
    void mockInputValidation();
    void mockActionsHaveNoHardwareEffect();
};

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
QTEST_GUILESS_MAIN(CoreTests)
#include "CoreTests.moc"
