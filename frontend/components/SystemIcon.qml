import QtQuick 2.15

Image {
    property string symbol: "shield"
    source: "qrc:/assets/system/" + symbol + ".svg"
    sourceSize.width: 64; sourceSize.height: 64
    fillMode: Image.PreserveAspectFit
    smooth: true; asynchronous: true
}
