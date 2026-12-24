#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QTimer>
#include <QDebug>
#include "core/Navigation.h"
#include "platform/Backend.h"
#include "platform/RemoteInput.h"
#include "services/MockServices.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    app.setApplicationName("KantOS");
    app.setOrganizationName("KantOS");

    auto mock = std::make_shared<MockServices>();
    Backend backend(mock, mock, mock, mock, mock, mock, mock, mock, mock, mock);
    Navigation navigation;
    RemoteInput remote;
    app.installEventFilter(&remote);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("backend", &backend);
    engine.rootContext()->setContextProperty("navigation", &navigation);
    engine.rootContext()->setContextProperty("remote", &remote);
    engine.load(QUrl(QStringLiteral("qrc:/Main.qml")));
    if (engine.rootObjects().isEmpty()) return 1;
    if (app.arguments().contains(QStringLiteral("--smoke"))) {
        const QStringList screens = {"home", "applications", "inputs", "media", "quickSettings", "settings",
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
