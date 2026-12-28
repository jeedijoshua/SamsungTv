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
#include <sys/resource.h>
#include <QTemporaryDir>
#include <QFile>
#ifdef Q_OS_MACOS
#include <mach/mach.h>
#endif
#include "core/Navigation.h"
#include "core/EnvironmentalStateManager.h"
#include "core/ApplicationManager.h"
#include "core/UserPreferences.h"
#include "core/ClockService.h"
#include "core/OverlayController.h"
#include "platform/Backend.h"
#include "platform/RemoteInput.h"
#include "services/ServiceRegistry.h"
#include "services/ScreenSharingService.h"
#include "services/SystemControls.h"
#include "services/PhonePairingService.h"
#include "services/WeatherService.h"

#ifdef KANTOS_PAIRING_REGRESSION
#include "tests/PairingModalProbe.h"
#endif

int main(int argc, char *argv[]) {
    QElapsedTimer startupClock; startupClock.start();
    QGuiApplication app(argc, argv);
    const int fontId = QFontDatabase::addApplicationFont(QStringLiteral(":/assets/fonts/Inter-Variable.ttf"));
    if (fontId >= 0) app.setFont(QFontDatabase::applicationFontFamilies(fontId).first());
    app.setApplicationName("KantOS");
    app.setOrganizationName("KantOS");
    app.setApplicationVersion(QStringLiteral("0.1.0"));
    QTemporaryDir validationSettings;
    bool automated = false;
#ifdef KANTOS_PAIRING_REGRESSION
    automated = true;
#endif
    for (const auto &arg : app.arguments())
        automated |= arg.startsWith("--capture") || arg.contains("smoke") || arg == "--measure" || arg == "--stability" || arg == "--wallpaper-regression";

    const bool developmentMode = app.arguments().contains(QStringLiteral("--dev")) ||
        (automated && !app.arguments().contains(QStringLiteral("--production-adapters")));
    ServiceRegistry services(developmentMode);
    Backend &backend = *services.backend();
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, &app,
                     [&services](Qt::ApplicationState state) {
                         if (state == Qt::ApplicationActive) { services.network()->refresh(); services.storage()->refresh(); services.audio()->refresh(); }
                     });
    EnvironmentalStateManager environment(nullptr, automated ? validationSettings.filePath("environment.ini") : QString());
    WeatherService weather(nullptr, automated ? validationSettings.filePath("weather.ini") : QString());
    QObject::connect(&weather, &WeatherService::changed, &environment, [&] { environment.setWeatherRain(weather.raining()); });
    environment.setWeatherRain(weather.raining());
    Navigation navigation;
    QString lastServiceScreen;
    QObject::connect(&navigation, &Navigation::changed, &app, [&]() {
        const QString screen = navigation.screen();
        if (screen == lastServiceScreen) return;
        lastServiceScreen = screen;
        if (screen == QStringLiteral("system") || screen == QStringLiteral("systemMore")) services.system()->refresh();
        else if (screen == QStringLiteral("network")) services.network()->refresh();
        else if (screen == QStringLiteral("storage")) services.storage()->refresh();
        else if (screen == QStringLiteral("files")) services.files()->loadNextBatch();
        else if (screen == QStringLiteral("sound")) services.audio()->refresh();
    });
    ApplicationManager applications(nullptr, automated ? validationSettings.filePath("applications.ini") : QString());
    ScreenSharingService sharing;
    SystemControls controls;
    QTemporaryDir measurementSettings;
    const bool measuring = app.arguments().contains("--measure");
    const bool animationCheck = app.arguments().contains("--animation-smoke");
    UserPreferences preferences(nullptr, automated ? measurementSettings.filePath("preferences.ini") : QString());
    ClockService clock(&preferences);
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, &clock,
                     [&clock](Qt::ApplicationState state) { if (state == Qt::ApplicationActive) clock.refresh(); });
    if (measuring) {
        for (const auto &arg : app.arguments()) if (arg.startsWith("--profile=")) preferences.setGraphicsQuality(arg.mid(10).toInt());
    }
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
    PhonePairingService phonePairing(app.arguments().contains(QStringLiteral("--dev")) &&
        app.arguments().contains(QStringLiteral("--trusted-lan-remote")), services.network(), &remote,
        services.media(), &backend);

#ifdef KANTOS_PAIRING_REGRESSION
    PairingModalProbe::isolate(phonePairing);
#endif
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("environment", &environment);
    engine.rootContext()->setContextProperty("weather", &weather);
    engine.rootContext()->setContextProperty("backend", &backend);
    engine.rootContext()->setContextProperty("systemService", services.system());
    engine.rootContext()->setContextProperty("networkService", services.network());
    engine.rootContext()->setContextProperty("storageService", services.storage());
    engine.rootContext()->setContextProperty("fileBrowser", services.files());
    engine.rootContext()->setContextProperty("mediaService", services.media());
    engine.rootContext()->setContextProperty("capabilityService", services.capabilities());
    engine.rootContext()->setContextProperty("navigation", &navigation);
    engine.rootContext()->setContextProperty("remote", &remote);
    engine.rootContext()->setContextProperty("applications", &applications);
    engine.rootContext()->setContextProperty("sharing", &sharing);
    engine.rootContext()->setContextProperty("controls", &controls);
    engine.rootContext()->setContextProperty("phonePairing", &phonePairing);
    engine.rootContext()->setContextProperty("preferences", &preferences);
    engine.rootContext()->setContextProperty("clockService", &clock);
    engine.rootContext()->setContextProperty("overlay", &overlay);
    engine.rootContext()->setContextProperty("developmentMode", app.arguments().contains(QStringLiteral("--dev")));
#ifdef KANTOS_MULTIMEDIA
    // AVFoundation creates an AppKit display link and aborts without a macOS GUI session.
    // Do not instantiate it on headless QPA platforms; retain the layered fallback.
#ifdef Q_OS_MACOS
    engine.rootContext()->setContextProperty("videoWallpaperAvailable", QGuiApplication::platformName() == QStringLiteral("cocoa"));
#else
    engine.rootContext()->setContextProperty("videoWallpaperAvailable", true);
#endif
#else
    engine.rootContext()->setContextProperty("videoWallpaperAvailable", false);
#endif
    engine.load(QUrl(QStringLiteral("qrc:/Main.qml")));
    if (engine.rootObjects().isEmpty()) return 1;
#ifdef KANTOS_PAIRING_REGRESSION
    QTimer::singleShot(1100, &app, [&] {
        app.exit(PairingModalProbe::run(engine.rootObjects().first(), phonePairing, navigation, overlay, remote) ? 0 : 1);
    });
#endif
    for (const QString &argument : app.arguments()) if (argument.startsWith(QStringLiteral("--media-smoke="))) {
        const QString path = argument.mid(QStringLiteral("--media-smoke=").size());
        navigation.go(QStringLiteral("media"));
        auto *media = services.media();
        if (!media->openFile(path)) {
            qWarning().noquote() << "MEDIA_SMOKE open failed:" << media->error();
            return 4;
        }
        QObject *root = engine.rootObjects().first();
        root->setProperty("mediaVideoSurface", true);
        root->setProperty("mediaFullscreen", true);
        const quint64 session = media->sessionSerial();
        struct SmokeState { bool started = false, paused = false, resumed = false, seeked = false, controls = false, replayed = false, done = false; qint64 pausedAt = 0; int framesAtPause = 0; };
        auto state = std::make_shared<SmokeState>();
        auto finish = [&app, media, root, state, session]() {
            if (state->done) return;
            state->done = true;
            const bool tracks = media->hasVideo() && media->videoTrackCount() > 0 && media->activeVideoTrack() >= 0;
            const bool decoded = media->videoFrames() > 0 && media->frameWidth() > 0 && media->frameHeight() > 0;
            const bool pass = state->started && state->paused && state->resumed && state->seeked && state->controls &&
                state->replayed && tracks && decoded && media->localVideoSinkAttached() &&
                media->sessionSerial() == session && media->kind() == QStringLiteral("video") &&
                media->error().isEmpty() && media->errorCode() == 0 && media->mediaStatus() != QStringLiteral("Invalid media");
            qInfo().noquote() << "MEDIA_SMOKE backend requested" << qEnvironmentVariable("QT_MEDIA_BACKEND", "Qt default (backend not exposed)")
                << "platform" << QGuiApplication::platformName() << "session" << session
                << "state" << media->state() << "status" << media->mediaStatus()
                << "hasVideo" << media->hasVideo() << "videoTracks" << media->videoTrackCount()
                << "activeVideoTrack" << media->activeVideoTrack() << "audioTracks" << media->audioTrackCount()
                << "validLocalFrames" << media->videoFrames() << "frameSize" << media->frameWidth() << "x" << media->frameHeight()
                << "sinkAttached" << media->localVideoSinkAttached() << "positionMs" << media->position()
                << "durationMs" << media->duration() << "volume" << media->volume() << "muted" << media->muted()
                << "errorCode" << media->errorCode() << "error" << media->error()
                << "checks started paused resumed seeked controls replayed tracks decoded"
                << state->started << state->paused << state->resumed << state->seeked << state->controls << state->replayed << tracks << decoded;
            root->setProperty("mediaFullscreen", false);
            media->stop();
            QCoreApplication::processEvents();
            auto *wallpaper = root->findChild<QObject *>("wallpaperSurface");
            const bool clean = media->source().isEmpty() && !root->property("mediaFullscreen").toBool() &&
                wallpaper && !wallpaper->property("suspended").toBool();
            qInfo() << "MEDIA_SMOKE cleanup" << clean << "exit" << (pass && clean ? 0 : 5);
            app.exit(pass && clean ? 0 : 5);
        };
        QTimer::singleShot(8500, &app, finish);
        QTimer::singleShot(1400, &app, [media, state, session, &app, finish]() {
            if (state->done) return;
            state->started = media->sessionSerial() == session && media->playing() && media->position() > 0 && media->videoFrames() > 0;
            state->pausedAt = media->position(); state->framesAtPause = media->videoFrames(); media->pause();
            QTimer::singleShot(650, &app, [media, state, &app, finish]() {
                if (state->done) return;
                state->paused = !media->playing() && qAbs(media->position() - state->pausedAt) < 500;
                media->play();
                media->setVolume(37); media->setMuted(true);
                const bool muted = media->volume() == 37 && media->muted();
                media->setMuted(false); media->setVolume(95);
                state->controls = muted && !media->muted() && media->volume() == 95;
                const qint64 target = media->duration() / 2;
                if (media->seekable() && target > 0) media->seek(target);
                QTimer::singleShot(1000, &app, [media, state, target, &app, finish]() {
                    if (state->done) return;
                    state->resumed = media->playing() && media->videoFrames() > state->framesAtPause;
                    state->seeked = media->seekable() && target > 0 && media->position() >= target - 1000;
                    if (media->seekable() && media->duration() > 500) media->seek(media->duration() - 250);
                    QTimer::singleShot(1100, &app, [media, state, &app, finish]() {
                        if (state->done) return;
                        const bool ended = media->mediaStatus() == QStringLiteral("Finished");
                        media->play();
                        QTimer::singleShot(700, &app, [media, state, ended, finish]() {
                            if (state->done) return;
                            state->replayed = ended && media->playing() && media->position() < media->duration() / 2;
                            finish();
                        });
                    });
                });
            });
        });
    }
    const bool wallpaperAssetPresent = QFile::exists(QStringLiteral(":/assets/wallpaper/cottage-silent.mp4"));
    if (app.arguments().contains(QStringLiteral("--dev")) || app.arguments().contains(QStringLiteral("--wallpaper-regression"))) {
        auto report = [&preferences, &engine, wallpaperAssetPresent]() {
            auto *surface = engine.rootObjects().first()->findChild<QObject *>("wallpaperSurface");
            const QStringList profiles = {"Eco", "Balanced", "Premium"};
            qInfo().noquote() << "Wallpaper profile:" << profiles.at(preferences.graphicsQuality())
                << "animated:" << preferences.animatedWallpaper() << "reducedMotion:" << preferences.reducedMotion()
                << "requested:" << preferences.videoRequested() << "assetBundled:" << wallpaperAssetPresent
                << "loaderActive:" << (surface && surface->property("videoActive").toBool())
                << "fallback:" << (surface && surface->property("layersRunning").toBool())
                << "failure:" << (surface ? surface->property("failureReason").toString() : QString());
        };
        QTimer::singleShot(0, &app, report);
        QObject::connect(&preferences, &UserPreferences::changed, &app, [report] { QTimer::singleShot(0, report); });
    }
    if (app.arguments().contains(QStringLiteral("--wallpaper-regression"))) {
        auto *surface = engine.rootObjects().first()->findChild<QObject *>("wallpaperSurface");
        navigation.home();
        preferences.setGraphicsQuality(0);
        QTimer::singleShot(250, &app, [&app, &engine, &preferences, surface, wallpaperAssetPresent] {
            bool passed = wallpaperAssetPresent && surface && !preferences.videoRequested() && !surface->property("videoActive").toBool();
            preferences.setGraphicsQuality(2);
            passed &= preferences.videoRequested() && surface->property("videoRequested").toBool();
            const bool backendAvailable = engine.rootContext()->contextProperty("videoWallpaperAvailable").toBool();
            passed &= surface->property("videoActive").toBool() == backendAvailable;
            if (!backendAvailable) passed &= surface->property("layersRunning").toBool();
            surface->setProperty("suspended", true);
            passed &= surface->property("videoActive").toBool() == backendAvailable
                && !surface->property("videoPlayingRequested").toBool() && !surface->property("layersRunning").toBool();
            surface->setProperty("suspended", false);
            passed &= surface->property("videoActive").toBool() == backendAvailable
                && surface->property("videoPlayingRequested").toBool() == backendAvailable;
            surface->setProperty("failed", true);
            passed &= !surface->property("videoActive").toBool() && surface->property("layersRunning").toBool();
            qInfo() << "Normal wallpaper policy regression:" << (passed ? "passed" : "failed") << "backendAvailable" << backendAvailable;
            app.exit(passed ? 0 : 5);
        });
    }
    if (animationCheck) {
        navigation.home(); preferences.setGraphicsQuality(0);
        auto passed = std::make_shared<bool>(true);
        auto *surface = engine.rootObjects().first()->findChild<QObject *>("wallpaperSurface");
        QTimer::singleShot(500, &app, [&, surface, passed] {
            *passed &= surface && !surface->property("videoActive").toBool() && !surface->property("layersRunning").toBool();
            preferences.setGraphicsQuality(1);
        });
        QTimer::singleShot(1000, &app, [&, surface, passed] {
            *passed &= surface && !surface->property("videoActive").toBool() && surface->property("layersRunning").toBool();
            preferences.setReducedMotion(true);
        });
        QTimer::singleShot(1500, &app, [&, surface, passed] {
            *passed &= surface && !surface->property("videoActive").toBool() && !surface->property("layersRunning").toBool();
            preferences.setReducedMotion(false); preferences.setGraphicsQuality(2);
        });
        QTimer::singleShot(5000, Qt::PreciseTimer, &app, [&, surface, passed] {
            *passed &= surface && (surface->property("videoActive").toBool() || surface->property("layersRunning").toBool());
            overlay.show();
        });
        QTimer::singleShot(5100, Qt::PreciseTimer, &app, [&, passed] {
            auto *centre = engine.rootObjects().first()->findChild<QObject *>("controlCentreOverlay");
            qInfo() << "ANIMATION opening opacity" << (centre ? centre->property("opacity") : QVariant());
            *passed &= centre && centre->property("opacity").toDouble() > 0 && centre->property("opacity").toDouble() < 1;
            overlay.hide(); // Interrupt the opening animation.
        });
        QTimer::singleShot(5500, Qt::PreciseTimer, &app, [&, passed] {
            auto *centre = engine.rootObjects().first()->findChild<QObject *>("controlCentreOverlay");
            qInfo() << "ANIMATION closed opacity" << (centre ? centre->property("opacity") : QVariant());
            *passed &= centre && centre->property("opacity").toDouble() == 0;
            preferences.setReducedMotion(true); overlay.show();
        });
        QTimer::singleShot(5600, Qt::PreciseTimer, &app, [&, passed] {
            auto *centre = engine.rootObjects().first()->findChild<QObject *>("controlCentreOverlay");
            qInfo() << "ANIMATION reduced opacity" << (centre ? centre->property("opacity") : QVariant());
            *passed &= centre && centre->property("opacity").toDouble() == 1;
            environment.setSelection(2); // Day, with reduced motion: immediate.
            preferences.setReducedMotion(false);
        });
        QTimer::singleShot(5700, Qt::PreciseTimer, &app, [&environment] { environment.setSelection(5); });
        QTimer::singleShot(6100, Qt::PreciseTimer, &app, [&, passed] {
            auto *shade = engine.rootObjects().first()->findChild<QObject *>("adaptiveEdgeShade");
            const double opacity = shade ? shade->property("opacity").toDouble() : -1;
            qInfo() << "ANIMATION environment intermediate opacity" << opacity;
            *passed &= opacity > 0.24 && opacity < 0.48;
        });
        QTimer::singleShot(8000, Qt::PreciseTimer, &app, [&, passed] {
            auto *shade = engine.rootObjects().first()->findChild<QObject *>("adaptiveEdgeShade");
            const double opacity = shade ? shade->property("opacity").toDouble() : -1;
            qInfo() << "ANIMATION environment settled opacity" << opacity;
            *passed &= qAbs(opacity - 0.48) < 0.005;
            qInfo() << "ANIMATION profiles, reduced motion, Control Centre, environmental shade" << (*passed ? "passed" : "failed");
            app.exit(*passed ? 0 : 4);
        });
    }
    if (measuring) {
        navigation.home();
        auto frameClock = std::make_shared<QElapsedTimer>();
        auto frames = std::make_shared<QVector<qint64>>();
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
        QObject::connect(window, &QQuickWindow::frameSwapped, &app, [&, frameClock, frames] {
            if (!frameClock->isValid()) { qInfo() << "MEASURE firstFrameMs" << startupClock.elapsed(); frameClock->start(); }
            else frames->append(frameClock->restart());
        });
        QTimer::singleShot(30000, &app, [&, frames] {
            struct rusage usage{}; getrusage(RUSAGE_SELF, &usage);
            qInfo() << "MEASURE profile" << preferences.graphicsQuality() << "elapsedMs" << startupClock.elapsed()
                    << "userCPUSeconds" << usage.ru_utime.tv_sec + usage.ru_utime.tv_usec / 1000000.0
                    << "systemCPUSeconds" << usage.ru_stime.tv_sec + usage.ru_stime.tv_usec / 1000000.0 << "maxRSS" << usage.ru_maxrss;
#ifdef Q_OS_MACOS
            mach_task_basic_info_data_t info{}; mach_msg_type_number_t count = MACH_TASK_BASIC_INFO_COUNT;
            if (task_info(mach_task_self(), MACH_TASK_BASIC_INFO, reinterpret_cast<task_info_t>(&info), &count) == KERN_SUCCESS)
                qInfo() << "MEASURE residentBytes" << info.resident_size;
#endif
            if (!frames->isEmpty()) { std::sort(frames->begin(), frames->end()); qInfo() << "MEASURE frameIntervals" << frames->size() << "median" << frames->at(frames->size()/2) << "p95" << frames->at(int((frames->size()-1)*0.95)); }
            app.quit();
        });
    }
    for (const auto &argument : app.arguments()) {
        if (argument.startsWith(QStringLiteral("--capture-screen=")))
            navigation.go(argument.mid(QStringLiteral("--capture-screen=").size()));
        if (argument.startsWith(QStringLiteral("--capture-environment="))) {
            navigation.home();
            environment.setSelection(argument.mid(QStringLiteral("--capture-environment=").size()).toInt());
        }
    }
    if (app.arguments().contains(QStringLiteral("--capture-clock-focus"))) {
        navigation.home();
        QTimer::singleShot(500, &app, [&engine]() {
            QMetaObject::invokeMethod(engine.rootObjects().first(), "handleAction",
                                      Q_ARG(QVariant, QVariant(QStringLiteral("up"))));
        });
    }
    if (app.arguments().contains(QStringLiteral("--capture-control"))) {
        navigation.home();
        QTimer::singleShot(500, &app, [&overlay] { overlay.show(); });
    }
    if (app.arguments().contains(QStringLiteral("--capture-long-date"))) {
        navigation.home();
        QTimer::singleShot(500, &app, [&engine]() {
            if (auto *header = engine.rootObjects().first()->findChild<QObject *>("globalHeader"))
                header->setProperty("dateText", QStringLiteral("Donnerstag, 26. Dezember 2026 · Mitteleuropäische Zeit"));
        });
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
    bool captureEnvironment = false;
    for (const auto &argument : app.arguments()) captureEnvironment |= argument.startsWith(QStringLiteral("--capture-environment="));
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
        QTimer::singleShot(captureLaunch ? 750 : captureReturn ? 1140 : captureEnvironment ? 2600 : 1800, &app, [&app, &engine, captureHd]() {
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
                                     "network", "picture", "environmentSchedule", "weather", "sound", "storage", "system", "security", "remoteDevices", "power"};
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
        QTimer::singleShot(1100, &app, [&app, &engine, &navigation, &overlay, &environment, &applications, &phonePairing]() {
            QObject *root = engine.rootObjects().first();
            auto *wallpaper = root->findChild<QObject *>("wallpaperSurface");
            auto *globalHeader = root->findChild<QObject *>("globalHeader");
            auto *notification = root->findChild<QObject *>("notificationOverlay");
            const auto action = [root](const char *name) {
                return QMetaObject::invokeMethod(root, "handleAction", Q_ARG(QVariant, QVariant(QString::fromLatin1(name))));
            };
            navigation.home();
            QCoreApplication::processEvents();
            action("up");
            auto *home = root->findChild<QObject *>("homeView");
            const bool heroRetained = home && home->property("selectedApp").toMap().value("name").toString() == QStringLiteral("Netflix");
            action("select");
            const bool clockOpened = overlay.open() && root->property("clockFocused").toBool();
            action("back");
            const bool clockRestored = !overlay.open() && root->property("clockFocused").toBool();
            action("down");
            action("down");
            for (int i=0; i<4; ++i) action("right");
            bool passed = heroRetained && wallpaper && globalHeader && notification;
            if (notification) passed &= notification->property("y").toDouble() >= 86.0;
            passed &= clockOpened && clockRestored && action("select") && navigation.screen() == QStringLiteral("sharing");
            passed = passed && action("control") && overlay.open();
            passed = passed && action("down") && overlay.index() == 1;
            passed = passed && action("back") && !overlay.open() && navigation.screen() == QStringLiteral("sharing");
            passed = passed && action("back") && navigation.screen() == QStringLiteral("home") && root->property("toolIndex").toInt() == 4;
            passed = passed && action("control") && action("control") && action("control") && overlay.open();
            passed = passed && action("home") && !overlay.open() && navigation.screen() == QStringLiteral("home");
            for (int i=0; i<6; ++i) action("right");
            passed &= action("select") && navigation.screen() == QStringLiteral("applications");
            passed &= action("back") && navigation.screen() == QStringLiteral("home") && root->property("dockIndex").toInt() == 6;
            action("home");
            action("up"); action("left");
            for (int i=0; i<3; ++i) action("left");
            passed &= action("select") && navigation.screen() == QStringLiteral("streaming");
            action("down"); action("up"); action("select");
            passed &= overlay.open() && root->property("clockFocused").toBool();
            action("back");
            passed &= !overlay.open() && root->property("clockFocused").toBool();
            action("home");
            action("up"); action("inputs");
            passed &= navigation.screen() == "inputs" && !root->property("clockFocused").toBool();
            action("home"); action("up"); action("select");
            for (int i=0; i<7; ++i) action("down");
            action("select");
            passed &= navigation.screen() == "picture" && !root->property("clockFocused").toBool();
            environment.setSelection(2);
            passed &= qAbs(wallpaper->property("edgeShadeOpacity").toDouble() - 0.24) < 0.001;
            environment.setSelection(5);
            passed &= qAbs(wallpaper->property("edgeShadeOpacity").toDouble() - 0.48) < 0.001;
            passed &= wallpaper == root->findChild<QObject *>("wallpaperSurface");
            const QList<QPair<QString, int>> routes = {{"settings",8}, {"network",6}, {"picture",7}, {"environmentSchedule",5}, {"weather",6}, {"sound",3}, {"storage",5}, {"system",8}, {"systemMore",8}, {"dateTime",3}, {"security",4}, {"remoteDevices",7}, {"remotePairing",7}, {"remoteAuthorized",phonePairing.devices().size() + 2}, {"power",3}, {"sharing",7}, {"media",6}, {"inputs",4}};
            QElapsedTimer dispatch; dispatch.start();
            for (const auto &route : routes) {
                navigation.go(route.first);
                QCoreApplication::processEvents();
                const int expectedTab = route.first == "inputs" || route.first == "sharing" ? 2 :
                    route.first == "media" ? 3 : 4;
                passed &= globalHeader && globalHeader->property("tabIndex").toInt() == expectedTab;
                for (int i=0; i<20; ++i) action("down");
                if (navigation.index() != route.second - 1) qWarning() << "Route bound mismatch" << route.first << navigation.index() << "expected" << route.second - 1;
                passed &= navigation.index() == route.second - 1;
                for (int i=0; i<20; ++i) action("up");
                passed &= navigation.index() == 0;
            }
            navigation.go(QStringLiteral("media"));
            root->setProperty("mediaVideoSurface", true);
            root->setProperty("mediaFullscreen", true);
            QCoreApplication::processEvents();
            passed &= wallpaper && wallpaper->property("suspended").toBool();
            passed &= root->findChild<QObject *>("localVideoOutput") != nullptr;
            action("control");
            passed &= overlay.open();
            action("back");
            passed &= !overlay.open() && root->property("mediaFullscreen").toBool();
            action("right");
            passed &= root->property("mediaControlIndex").toInt() == 1;
            action("back");
            QCoreApplication::processEvents();
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            passed &= !root->property("mediaFullscreen").toBool() && !wallpaper->property("suspended").toBool()
                && root->findChild<QObject *>("localVideoOutput") == nullptr;
            navigation.back();
            navigation.go(QStringLiteral("files"));
            QCoreApplication::processEvents();
            passed &= globalHeader && globalHeader->property("tabIndex").toInt() == 3;
            passed &= !root->property("rows").toList().isEmpty();
            action("down");
            passed &= navigation.index() == 1;
            action("back");
            passed &= navigation.screen() == QStringLiteral("inputs");
            navigation.go(QStringLiteral("settings"));
            navigation.setIndex(0, 8);
            action("up");
            passed &= root->property("headerZone").toString() == QStringLiteral("status") && root->property("clockFocused").toBool();
            action("select");
            passed &= overlay.open();
            action("back");
            passed &= !overlay.open() && root->property("clockFocused").toBool();
            action("left"); action("left"); action("select");
            passed &= navigation.screen() == QStringLiteral("media") && globalHeader->property("tabIndex").toInt() == 3;
            action("down"); action("back");
            passed &= navigation.screen() == QStringLiteral("settings") && navigation.index() == 0;
            applications.launch(QStringLiteral("netflix"));
            QCoreApplication::processEvents();
            passed &= notification && !notification->property("message").toString().isEmpty() &&
                notification->property("y").toDouble() >= 86.0;
            applications.clearMessage();
            qInfo() << "Navigation dispatch 560 actions elapsed microseconds" << dispatch.nsecsElapsed()/1000;
            root->setProperty("pendingPower", "Restart");
            const QString modalRoute = navigation.screen();
            action("inputs"); action("down"); action("control");
            passed &= navigation.screen() == modalRoute && !overlay.open();
            action("back"); passed &= root->property("pendingPower").toString().isEmpty();
            navigation.go(QStringLiteral("controlCentre"));
            QCoreApplication::processEvents();
            passed &= globalHeader && globalHeader->property("tabIndex").toInt() == 0;
            qInfo() << "QML interaction smoke:" << (passed ? "passed" : "failed");
            app.exit(passed ? 0 : 3);
        });
    }
    if (app.arguments().contains(QStringLiteral("--stability"))) {
        const int previousQuality = preferences.graphicsQuality();
        QObject::connect(&app, &QCoreApplication::aboutToQuit, &preferences, [&preferences, previousQuality] { preferences.setGraphicsQuality(previousQuality); });
        auto elapsed = std::make_shared<QElapsedTimer>(); elapsed->start();
        auto steps = std::make_shared<int>(0);
        auto frames = std::make_shared<QVector<qint64>>();
        auto frameClock = std::make_shared<QElapsedTimer>();
        QObject::connect(qobject_cast<QQuickWindow *>(engine.rootObjects().first()), &QQuickWindow::frameSwapped, &app, [frames, frameClock] {
            if (frameClock->isValid()) frames->append(frameClock->restart()); else frameClock->start();
        });
        auto timer = new QTimer(&app); timer->setInterval(100);
        navigation.home();
        QObject::connect(timer, &QTimer::timeout, &app, [&, elapsed, steps, timer, frames] {
            const auto ms = elapsed->elapsed();
            preferences.setGraphicsQuality(qMin(2, int(ms / 300000)));
            auto *root = engine.rootObjects().first();
            const QStringList actions = {"home", "up", "select", "down", "back", "down", "right", "select", "back", "inputs", "down", "select", "home", "control", "control"};
            QMetaObject::invokeMethod(root, "handleAction", Q_ARG(QVariant, QVariant(actions.at((*steps)++ % actions.size()))));
            if (*steps % 600 == 0 || ms >= 900000) {
                struct rusage usage{}; getrusage(RUSAGE_SELF, &usage);
                qInfo() << "STABILITY" << ms << "ms actions" << *steps << "profile" << preferences.graphicsQuality()
                        << "maxRSS" << usage.ru_maxrss << "userSeconds" << usage.ru_utime.tv_sec << "systemSeconds" << usage.ru_stime.tv_sec;
#ifdef Q_OS_MACOS
                mach_task_basic_info_data_t info{}; mach_msg_type_number_t count = MACH_TASK_BASIC_INFO_COUNT;
                if (task_info(mach_task_self(), MACH_TASK_BASIC_INFO, reinterpret_cast<task_info_t>(&info), &count) == KERN_SUCCESS)
                    qInfo() << "STABILITY residentBytes" << info.resident_size;
#endif
                if (!frames->isEmpty()) { std::sort(frames->begin(), frames->end()); qInfo() << "STABILITY frames" << frames->size() << "median" << frames->at(frames->size()/2) << "p95" << frames->at(int((frames->size()-1)*0.95)); frames->clear(); }
            }
            if (ms >= 900000) { timer->stop(); app.quit(); }
        });
        timer->start();
    }
    return app.exec();
}
