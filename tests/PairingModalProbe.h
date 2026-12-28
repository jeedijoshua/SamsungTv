#pragma once

// Compiled only into the regression executable; no sockets, real credentials or
// saved device registry are used. Exercises the actual root QML and dispatcher.
class PairingModalProbe {
public:
    static inline qint64 now = 1000;
    static void isolate(PhonePairingService &service) {
        service.m_authority = LanPairingAuthority([] { return now; }, {}, [] { return now; });
    }
    static bool run(QObject *root, PhonePairingService &service, Navigation &navigation,
                    OverlayController &overlay, RemoteInput &input) {
        bool passed = true;
        auto check = [&](bool condition, const char *label) {
            if (!condition) { qWarning() << "PAIRING_MODAL FAIL" << label; passed = false; }
        };
        auto flush = [] { QCoreApplication::processEvents(); };
        auto action = [&](const char *name) { emit input.action(QString::fromLatin1(name)); flush(); };
        auto &authority = service.m_authority;
        auto request = [&] {
            const auto token = authority.beginPairing();
            const auto id = authority.requestApproval(token, QStringLiteral("Family iPhone"), QStringLiteral("phone"));
            emit service.changed(); flush();
            check(!id.isEmpty(), "request created");
            check(authority.requestApproval(token, "Duplicate").isEmpty(), "duplicate rejected");
            return id;
        };
        auto *dialog = root->findChild<QObject *>("pairingApprovalDialog");
        auto *wallpaper = root->findChild<QObject *>("wallpaperSurface");
        if (!dialog || !wallpaper) return false;
        QString credential;
        for (const QString &route : {QString("home"), QString("settings"), QString("control"), QString("media")}) {
            overlay.hide(); navigation.go(route == "control" ? "settings" : route);
            if (route == "control") { overlay.show(); overlay.move(2, 8); }
            root->setProperty("mediaVideoSurface", route == "media");
            root->setProperty("mediaFullscreen", route == "media");
            flush();
            const auto screen = navigation.screen(); const int index = navigation.index();
            const bool centre = overlay.open(); const int centreIndex = overlay.index();
            const auto zone = root->property("homeZone");
            const auto control = root->property("mediaControlIndex");
            const bool suspended = wallpaper->property("suspended").toBool();
            auto unchanged = [&] {
                check(navigation.screen() == screen && navigation.index() == index
                    && overlay.open() == centre && overlay.index() == centreIndex
                    && root->property("homeZone") == zone && root->property("mediaControlIndex") == control
                    && wallpaper == root->findChild<QObject *>("wallpaperSurface")
                    && wallpaper->property("suspended").toBool() == suspended, "underlying route/focus/media preserved");
            };
            const int count = authority.rememberedCount();
            auto id = request();
            check(dialog->property("open").toBool() && root->property("pairingChoice").toInt() == 0, "visible/default decline");
            check(dialog->property("detail").toString().contains("Family iPhone")
                && dialog->property("detail").toString().contains("phone"), "name/category binding");
            action("right"); check(root->property("pairingChoice").toInt() == 1, "right focus");
            action("left"); check(root->property("pairingChoice").toInt() == 0, "left focus");
            action("control"); unchanged();
            action("back");
            check(!dialog->property("open").toBool() && authority.wasDeclined(id)
                && authority.rememberedCount() == count, "back declines without registration");
            unchanged();
            id = request(); action("select");
            check(authority.wasDeclined(id) && !dialog->property("open").toBool(), "default OK declines");
            id = request(); action("right"); action("select");
            auto approved = authority.takeApproved(id); credential = approved.deviceCredential;
            check(!credential.isEmpty() && authority.rememberedCount() == count + 1
                && !dialog->property("open").toBool(), "allow remembers and closes");
            authority.revoke(approved.session);
            const auto renewed = authority.authenticateDevice(credential);
            check(!renewed.isEmpty(), "remembered reconnect");
            authority.revoke(renewed); // Offline authorizations still occupy slots.
            emit service.changed(); flush();
            check(!dialog->property("open").toBool(), "reconnect has no approval"); unchanged();
            id = request(); now += 60001; authority.expire(); emit service.changed(); flush();
            check(!dialog->property("open").toBool() && !authority.approve(id, true), "expiry closes and rejects stale approval");
            qInfo() << "PAIRING_MODAL route checked" << route;
        }
        auto id = request(); action("right"); action("select");
        authority.takeApproved(id);
        check(authority.rememberedCount() == 5 && authority.beginPairing().isEmpty(), "five-device capacity");
        check(!authority.authenticateDevice(credential).isEmpty(), "remembered reconnect at capacity");
        check(!authority.authorize("invalid", "select"), "unauthorized command rejected");
        root->setProperty("mediaFullscreen", false); root->setProperty("mediaVideoSurface", false);
        overlay.hide(); navigation.home(); flush();
        action("home"); action("up"); action("select");
        check(overlay.open(), "ordinary clock navigation restored");
        qInfo() << "PAIRING_MODAL" << (passed ? "PASS" : "FAIL");
        return passed;
    }
};
