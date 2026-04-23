import QtQuick 2.15
import QtQuick.Controls 2.15

Window {
    width: 600
    height: 400
    visible: true
    title: "Server List"
    Component.onCompleted: {
            serverManager.readFromCsv("/Users/nandu/qt_introduction/Qml/ServerDataMentanance/servers.csv")
        }

    Row {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 15

        Column {
            width: parent.width * 0.4
            height: parent.height
            spacing: 5

            Button {
                id: loadBtn
                text: "refresh Servers"
                width: parent.width
                onClicked: {
                    serverManager.readFromCsv("/Users/nandu/qt_introduction/Qml/ServerDataMentanance/servers.csv")

                }
            }

            ListView {
                id: mainList
                width: parent.width
                height: parent.height - loadBtn.height - parent.spacing
                model: serverManager
                clip: true

                delegate: ItemDelegate {
                    width: parent.width
                    text: name + " (" + ipAddress + ")"

                    highlighted: ListView.isCurrentItem

                    onClicked: {
                        mainList.currentIndex = index
                    }
                }
            }
        }

        Button {
            text: "Add ->"
            anchors.verticalCenter: parent.verticalCenter
            onClicked: {
                if (mainList.currentIndex !== -1) {
                    serverManager.addToSubServer(mainList.currentIndex)
                }
            }
        }

        Column {
            width: parent.width * 0.4
            height: parent.height
            spacing: 5

            Text {
                text: "Sub Servers (List 2)"
                font.bold: true
                height: loadBtn.height
                verticalAlignment: Text.AlignVCenter
            }

            ListView {
                id: subList
                width: parent.width
                height: parent.height - loadBtn.height - parent.spacing
                clip: true

                model: serverManager.subServerList

                delegate: ItemDelegate {
                    width: parent.width
                    text: modelData.name + " (" + modelData.ipAddress + ")"
                }
            }
        }
    }
}