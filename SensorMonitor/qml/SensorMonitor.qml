import QtQuick 2.0
import QtQuick.Window 2.0

Window {
    id: appWindow
    visible: true
    width: Screen.width
    height: Screen.height
    color: "black"

    property bool showLogs: false

    Loader {
        anchors.fill: parent
        source: appWindow.showLogs ? "pages/LogsPage.qml" : "pages/MainPage.qml"

        onLoaded: {
            if (!appWindow.showLogs) {
                item.openLogs.connect(function() {
                    appWindow.showLogs = true
                })
            } else {
                item.goBack.connect(function() {
                    appWindow.showLogs = false
                })
            }
        }
    }
}
