#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QTimer>
#include <QDebug>
#include <QImage>
#include "core/Navigation.h"
#include "core/ApplicationManager.h"
#include "core/UserPreferences.h"
#include "platform/Backend.h"
#include "platform/RemoteInput.h"
#include "services/MockServices.h"
#include "services/ScreenSharingService.h"
#include "services/SystemControls.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    app.setApplicationName("KantOS");
    app.setOrganizationName("KantOS");

    auto mock = std::make_shared<MockServices>();
    Backend backend(mock, mock, mock, mock, mock, mock, mock, mock, mock, mock);
    Navigation navigation;
    ApplicationManager applications;
    ScreenSharingService sharing;
    SystemControls controls;
    UserPreferences preferences;
    RemoteInput remote;
    app.installEventFilter(&remote);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("backend", &backend);
    engine.rootContext()->setContextProperty("navigation", &navigation);
    engine.rootContext()->setContextProperty("remote", &remote);
    engine.rootContext()->setContextProperty("applications", &applications);
    engine.rootContext()->setContextProperty("sharing", &sharing);
    engine.rootContext()->setContextProperty("controls", &controls);
    engine.rootContext()->setContextProperty("preferences", &preferences);
    engine.rootContext()->setContextProperty("developmentMode", app.arguments().contains(QStringLiteral("--dev")));
    engine.load(QUrl(QStringLiteral("qrc:/Main.qml")));
    if (engine.rootObjects().isEmpty()) return 1;
    for (const auto &argument : app.arguments()) {
        if (argument.startsWith(QStringLiteral("--capture-screen=")))
            navigation.go(argument.mid(QStringLiteral("--capture-screen=").size()));
    }
    if (app.arguments().contains(QStringLiteral("--capture-fullscreen"))) {
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
        if (window) window->showFullScreen();
    }
    if (app.arguments().contains(QStringLiteral("--capture")) ||
        app.arguments().contains(QStringLiteral("--capture-fullscreen"))) {
        QTimer::singleShot(1800, &app, [&app, &engine]() {
            auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
            const bool saved = window && window->grabWindow().save(QStringLiteral("/private/tmp/kantos-home.png"));
            qInfo() << "QML capture:" << (saved ? "saved" : "failed");
            app.exit(saved ? 0 : 2);
        });
    }
    if (app.arguments().contains(QStringLiteral("--smoke"))) {
        const QStringList screens = {"home", "applications", "controlCentre", "quickSettings", "sharing", "inputs", "media", "settings",
                                     "network", "picture", "sound", "storage", "system", "security", "power"};
        auto step = std::make_shared<int>(0);
        auto timer = new QTimer(&app);
        timer->setInterval(80);
        QObject::connect(timer, &QTimer::timeout, &app, [&, step, screens, timer]() {
            if (*step == screens.size()) {
                timer->stop();
                qInfo() << "QML smoke: visited" << *step << "screens";
                app.quit();
                return;
            }
            navigation.go(screens.at((*step)++));
            if (*step == 4) { backend.selectInput("HDMI 1"); backend.toggleWifi(); backend.volumeStep(5); }
        });
        QTimer::singleShot(100, timer, [timer]() { timer->start(); });
    }
    return app.exec();
}
