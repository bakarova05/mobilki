import QtQuick 2.0

Item {
    id: logsPage
    width: parent ? parent.width : 1080
    height: parent ? parent.height : 1920

    signal goBack()

    Rectangle {
        anchors.fill: parent
        color: "black"
    }

    Text {
        id: title
        text: "История температуры"
        font.pixelSize: 30
        color: "white"
        anchors.top: parent.top
        anchors.topMargin: 40
        anchors.horizontalCenter: parent.horizontalCenter
    }

    Rectangle {
        id: backButton
        width: 200
        height: 50
        color: "#0078D7"
        radius: 10
        anchors.top: parent.top
        anchors.topMargin: 20
        anchors.left: parent.left
        anchors.leftMargin: 20

        Text {
            anchors.centerIn: parent
            text: "Назад"
            color: "white"
            font.pixelSize: 20
        }

        MouseArea {
            anchors.fill: parent
            onClicked: logsPage.goBack()
        }
    }

    ListView {
        id: logsList
        anchors.top: title.bottom
        anchors.topMargin: 20
        anchors.bottom: parent.bottom
        width: parent.width

        model: ListModel {
            id: listModel
        }

        delegate: Rectangle {
            width: ListView.view.width
            height: 60
            color: "#222222"

            Row {
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 20
                spacing: 40

                Text {
                    text: model.time
                    color: "gray"
                    font.pixelSize: 18
                }

                Text {
                    text: model.temp + " °C"
                    color: "white"
                    font.pixelSize: 20
                }
            }
        }
    }

    Component.onCompleted: {
        var history = dbLogger.getHistory(50)
        for (var i = 0; i < history.length; i++) {
            listModel.append({
                time: history[i].time,
                temp: history[i].temp
            })
        }
    }
}
