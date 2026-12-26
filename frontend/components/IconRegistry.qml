pragma Singleton
import QtQuick 2.15

QtObject {
    function source(symbol) {
        var aliases = {
            network: "wifi", sound: "volume", security: "shield",
            inputs: "hdmi", screenMirroring: "sharing",
            system: "info", liveTv: "livetv", fileManager: "files"
        }
        return "qrc:/assets/system/" + (aliases[symbol] || symbol) + ".svg"
    }
    function application(id) { return "qrc:/assets/app-icons/" + id + ".svg" }
    function hero(id) { return "qrc:/assets/hero/" + id + ".svg" }
}
