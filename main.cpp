#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QTimer>
#include <QDebug>
#include <QImage>
#include <QFontDatabase>
#include <QElapsedTimer>
#include <QVariant>
#include <algorithm>
#include "core/Navigation.h"
#include "core/EnvironmentalStateManager.h"
#include "core/ApplicationManager.h"
#include "core/UserPreferences.h"
#include "core/OverlayController.h"
#include "platform/Backend.h"
#include "platform/RemoteInput.h"
#include "services/MockServices.h"
#include "services/ScreenSharingService.h"
#include "services/SystemControls.h"
#include "services/PhonePairingService.h"
#include "services/WeatherService.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    const int fontId = QFontDatabase::addApplicationFont(QStringLiteral(":/assets/fonts/Inter-Variable.ttf"));
    if (fontId >= 0) app.setFont(QFontDatabase::applicationFontFamilies(fontId).first());
    app.setApplicationName("KantOS");
    app.setOrganizationName("KantOS");

    auto mock = std::make_shared<MockServices>();
    Backend backend(mock, mock, mock, mock, mock, mock, mock, mock, mock, mock);
    EnvironmentalStateManager environment;
    WeatherService weather;
    QObject::connect(&weather, &WeatherService::changed, &environment, [&] { environment.setWeatherRain(weather.raining()); });
    environment.setWeatherRain(weather.raining());
    Navigation navigation;
    ApplicationManager applications;
    ScreenSharingService sharing;
    SystemControls controls;
    PhonePairingService phonePairing;
    UserPreferences preferences;
    if (app.arguments().contains(QStringLiteral("--video-smoke"))) {
        const int previousQuality = preferences.graphicsQuality();
        const bool previousMotion = preferences.reducedMotion();
        const bool previousAnimated = preferences.animatedWallpaper();
        preferences.setReducedMotion(false);
        preferences.setAnimatedWallpaper(true);
        preferences.setGraphicsQuality(2);
        QTimer::singleShot(23000, &app, [&app, &preferences, previousQuality, previousMotion, previousAnimated]() {
            preferences.setGraphicsQuality(previousQuality);
            preferences.setReducedMotion(previousMotion);
            preferences.setAnimatedWallpaper(previousAnimated);
            app.quit();
        });
    }
    OverlayController overlay;
    RemoteInput remote;
    app.installEventFilter(&remote);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("environment", &environment);
    engine.rootContext()->setContextProperty("weather", &weather);
    engine.rootContext()->setContextProperty("backend", &backend);
    engine.rootContext()->setContextProperty("navigation", &navigation);
    engine.rootContext()->setContextProperty("remote", &remote);
    engine.rootContext()->setContextProperty("applications", &applications);
    engine.rootContext()->setContextProperty("sharing", &sharing);
    engine.rootContext()->setContextProperty("controls", &controls);
    engine.rootContext()->setContextProperty("phonePairing", &phonePairing);
    engine.rootContext()->setContextProperty("preferences", &preferences);
    engine.rootContext()->setContextProperty("overlay", &overlay);
    engine.rootContext()->setContextProperty("developmentMode", app.arguments().contains(QStringLiteral("--dev")));
#ifdef KANTOS_MULTIMEDIA
    engine.rootContext()->setContextProperty("videoWallpaperAvailable", true);
#else
    engine.rootContext()->setContextProperty("videoWallpaperAvailable", false);
#endif
    engine.load(QUrl(QStringLiteral("qrc:/Main.qml")));
    if (engine.rootObjects().isEmpty()) return 1;
    for (const auto &argument : app.arguments()) {
        if (argument.startsWith(QStringLiteral("--capture-screen=")))
            navigation.go(argument.mid(QStringLiteral("--capture-screen=").size()));
    }
    if (app.arguments().contains(QStringLiteral("--capture-notification")))
        applications.launch(QStringLiteral("netflix"));
    if (app.arguments().contains(QStringLiteral("--capture-dialog=sharing"))) {
        navigation.go(QStringLiteral("sharing"));
        sharing.enableDemo();
        sharing.requestConnection(QStringLiteral("Demo device"));
    }
    if (app.arguments().contains(QStringLiteral("--capture-dialog=power"))) {
        navigation.go(QStringLiteral("power"));
        QTimer::singleShot(500, &app, [&engine]() {
            if (!engine.rootObjects().first()->setProperty("pendingPower", QStringLiteral("Restart")))
                qWarning() << "Could not trigger power dialog capture";
        });
    }
    const bool captureHd = app.arguments().contains(QStringLiteral("--capture-hd"));
    if (captureHd) {
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
        if (window) window->resize(1920, 1080);
    }
    if (app.arguments().contains(QStringLiteral("--capture-fullscreen"))) {
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
        if (window) window->showFullScreen();
    }
    const bool captureLaunch = app.arguments().contains(QStringLiteral("--capture-launch-frame"));
    const bool captureReturn = app.arguments().contains(QStringLiteral("--capture-return-frame"));
    if (captureLaunch || captureReturn) {
        QTimer::singleShot(650, &app, [&engine]() {
            const bool invoked = QMetaObject::invokeMethod(engine.rootObjects().first(), "openAppId",
                                                    Q_ARG(QVariant, QVariant(QStringLiteral("settings"))));
            if (!invoked) qWarning() << "Could not trigger UI launch capture";
        });
        if (captureReturn) QTimer::singleShot(1050, &app, [&engine]() {
            QMetaObject::invokeMethod(engine.rootObjects().first(), "handleAction",
                                      Q_ARG(QVariant, QVariant(QStringLiteral("back"))));
        });
    }
    if (app.arguments().contains(QStringLiteral("--capture")) || captureHd || captureLaunch || captureReturn ||
        app.arguments().contains(QStringLiteral("--capture-fullscreen"))) {
        QTimer::singleShot(captureLaunch ? 750 : captureReturn ? 1140 : 1800, &app, [&app, &engine, captureHd]() {
            auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
            const QImage image = window ? window->grabWindow() : QImage();
            const bool saved = !image.isNull() &&
                (captureHd ? image.scaled(1920, 1080, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
                           : image).save(captureHd ? QStringLiteral("/private/tmp/kantos-hd.png")
                                            : QStringLiteral("/private/tmp/kantos-home.png"));
            qInfo() << "QML capture:" << (saved ? "saved" : "failed");
            app.exit(saved ? 0 : 2);
        });
    }
    if (app.arguments().contains(QStringLiteral("--smoke"))) {
        auto frameClock = std::make_shared<QElapsedTimer>();
        auto frameIntervals = std::make_shared<QVector<qint64>>();
        if (auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first())) {
            QObject::connect(window, &QQuickWindow::frameSwapped, &app, [frameClock, frameIntervals]() {
                if (frameClock->isValid()) frameIntervals->append(frameClock->restart());
                else frameClock->start();
            });
        }
        const QStringList screens = {"home", "applications", "controlCentre", "quickSettings", "sharing", "inputs", "media", "settings",
                                     "network", "picture", "environmentSchedule", "sound", "storage", "system", "security", "remoteDevices", "power"};
        auto step = std::make_shared<int>(0);
        auto timer = new QTimer(&app);
        timer->setInterval(80);
        QObject::connect(timer, &QTimer::timeout, &app, [&, step, screens, timer, frameIntervals]() {
            if (*step == screens.size()) {
                timer->stop();
                qInfo() << "QML smoke: visited" << *step << "screens";
                if (!frameIntervals->isEmpty()) {
                    std::sort(frameIntervals->begin(), frameIntervals->end());
                    const auto percentile = [frameIntervals](double fraction) {
                        return frameIntervals->at(static_cast<int>(fraction * (frameIntervals->size() - 1)));
                    };
                    qInfo() << "Frame swap intervals (ms), samples" << frameIntervals->size()
                            << "median" << percentile(0.5) << "p95" << percentile(0.95)
                            << "max" << frameIntervals->last();
                }
                app.quit();
                return;
            }
            navigation.go(screens.at((*step)++));
            if (*step == 4) { backend.selectInput("HDMI 1"); backend.toggleWifi(); backend.volumeStep(5); }
        });
        QTimer::singleShot(100, timer, [timer]() { timer->start(); });
    }
    if (app.arguments().contains(QStringLiteral("--interaction-smoke"))) {
        QTimer::singleShot(1100, &app, [&app, &engine, &navigation, &overlay]() {
            QObject *root = engine.rootObjects().first();
            const auto action = [root](const char *name) {
                return QMetaObject::invokeMethod(root, "handleAction", Q_ARG(QVariant, QVariant(QString::fromLatin1(name))));
            };
            navigation.home();
            action("up");
            action("select");
            const bool clockOpened = overlay.open() && root->property("clockFocused").toBool();
            action("back");
            const bool clockRestored = !overlay.open() && root->property("clockFocused").toBool();
            action("down");
            navigation.setIndex(6, 12);
            bool passed = clockOpened && clockRestored && action("select") && navigation.screen() == QStringLiteral("sharing");
            passed = passed && action("control") && overlay.open();
            passed = passed && action("down") && overlay.index() == 1;
            passed = passed && action("back") && !overlay.open() && navigation.screen() == QStringLiteral("sharing");
            passed = passed && action("back") && navigation.screen() == QStringLiteral("home") && navigation.index() == 6;
            passed = passed && action("control") && action("control") && action("control") && overlay.open();
            passed = passed && action("home") && !overlay.open() && navigation.screen() == QStringLiteral("home");
            qInfo() << "QML interaction smoke:" << (passed ? "passed" : "failed");
            app.exit(passed ? 0 : 3);
        });
    }
    return app.exec();
}
