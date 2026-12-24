#include "MockServices.h"
#include <QtGlobal>

QStringList MockServices::applications() const { return {"Media", "Inputs", "Settings", "About KantOS"}; }
QString MockServices::launch(const QString &id) {
    if (!applications().contains(id)) return "Unknown application";
    return id + " is a demo entry; no external process was started";
}
void MockServices::setVolume(int value) { m_volume = qBound(0, value, 100); }
void MockServices::setPictureMode(const QString &mode) {
    if (QStringList{"Cinema", "Standard", "Vivid"}.contains(mode)) m_pictureMode = mode;
}
QStringList MockServices::inputs() const { return {"TV", "HDMI 1", "HDMI 2", "AV"}; }
void MockServices::select(const QString &input) { if (inputs().contains(input)) m_input = input; }
QStringList MockServices::items() const { return {"Nature reel", "City lights", "Family album"}; }
QString MockServices::open(const QString &id) {
    if (!items().contains(id)) return "Unknown media item";
    return id + " is a demo item; no file was opened";
}
QString MockServices::request(const QString &action) {
    if (action != "Sleep" && action != "Restart" && action != "Power off") return "Unknown power action";
    return action + " is simulated; this computer remains on";
}
