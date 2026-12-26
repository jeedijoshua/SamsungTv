import QtQuick 2.15
import "." as Design

Image {
    property string symbol: "shield"
    source: Design.IconRegistry.source(symbol)
    sourceSize.width: 64; sourceSize.height: 64
    fillMode: Image.PreserveAspectFit
    smooth: true; asynchronous: true
}
