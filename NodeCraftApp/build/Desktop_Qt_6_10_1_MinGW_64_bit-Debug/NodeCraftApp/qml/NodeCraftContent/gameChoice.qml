

/*
This is a UI file (.ui.qml) that is intended to be edited in Qt Design Studio only.
It is supposed to be strictly declarative and only uses a subset of QML. If you edit
this file manually, you might introduce QML code that is not supported by Qt Design Studio.
Check out https://doc.qt.io/qtcreator/creator-quick-ui-forms.html for details on .ui.qml files.
*/
import QtQuick
import QtQuick.Controls
import NodeCraftApp

Rectangle {
    id: rectangle
    width: Constants.width
    height: Constants.height

    color: Constants.backgroundColor

    Text {
        id: title1
        y: 167
        color: "#000000"
        text: qsTr("Node")
        anchors.topMargin: -400
        font.bold: true
        font.family: "Segoe UI"
        minimumPixelSize: 19
        font.pointSize: 93
        SequentialAnimation {
            id: animation1
            ColorAnimation {
                id: colorAnimation3
                target: rectangle
                property: "color"
                to: "#2294c6"
                from: Constants.backgroundColor
            }

            ColorAnimation {
                id: colorAnimation4
                target: rectangle
                property: "color"
                to: Constants.backgroundColor
                from: "#2294c6"
            }
        }
        anchors.horizontalCenterOffset: -161
        anchors.horizontalCenter: parent.horizontalCenter
    }

    Text {
        id: title2
        y: 167
        color: "#ff0000"
        text: qsTr("Craft")
        anchors.topMargin: -400
        font.bold: true
        font.family: "Segoe UI"
        font.pointSize: 93
        minimumPixelSize: 19
        anchors.horizontalCenterOffset: 150
        anchors.horizontalCenter: parent.horizontalCenter

        SequentialAnimation {
            id: animation

            ColorAnimation {
                id: colorAnimation1
                target: rectangle
                property: "color"
                to: "#2294c6"
                from: Constants.backgroundColor
            }

            ColorAnimation {
                id: colorAnimation2
                target: rectangle
                property: "color"
                to: Constants.backgroundColor
                from: "#2294c6"
            }
        }
    }

    states: [
        State {
            name: "clicked"

            PropertyChanges {
                target: title2
                text: qsTr("Button Checked")
            }
        }
    ]
}

/*##^##
Designer {
    D{i:0}D{i:9;invisible:true}
}
##^##*/

