import QtQuick 2.0

Item {
    id: mainPage
    width: parent ? parent.width : 1080
    height: parent ? parent.height : 1920

    signal openLogs()

    Rectangle {
        anchors.fill: parent
        color: "black"
    }

    Column {
        anchors.centerIn: parent
        width: parent.width * 0.9
        spacing: 30

        Text {
            text: "Мониторинг датчиков"
            font.pixelSize: 30
            color: "white"
            anchors.horizontalCenter: parent.horizontalCenter
        }

        Text {
            id: tempText
            text: "23.5 °C"
            font.pixelSize: 80
            color: "#00FF00"
            anchors.horizontalCenter: parent.horizontalCenter
        }

        Text {
            text: "Текущая температура"
            font.pixelSize: 24
            color: "gray"
            anchors.horizontalCenter: parent.horizontalCenter
        }

        Rectangle {
            width: parent.width
            height: 60
            color: "#1E8E3E"
            radius: 10

            Text {
                anchors.centerIn: parent
                text: "Подключено к STM"
                color: "white"
                font.pixelSize: 20
            }
        }

        Rectangle {
            width: parent.width
            height: 60
            color: "#0078D7"
            radius: 10
            anchors.horizontalCenter: parent.horizontalCenter

            Text {
                anchors.centerIn: parent
                text: "Показать историю"
                color: "white"
                font.pixelSize: 20
            }

            MouseArea {
                anchors.fill: parent
                onClicked: mainPage.openLogs()
            }
        }
    }

    Timer {
        interval: 2000
        running: true
        repeat: true
        onTriggered: {
            var t = (20 + Math.random() * 10).toFixed(1)
            tempText.text = t + " °C"
            logBridge.writeLog("TEMP:" + t)
            dbLogger.saveMeasurement(parseFloat(t))
            console.log("Данные датчика: " + t)
        }
    }
}
