import QtQuick
import QtQuick.Controls
import NodeCraftApp

Rectangle {
    id: rectangle
    width: Constants.width
    height: Constants.height
    color: "#EAEAEA"



    Text {
        id: title1
        y: 219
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
                from: "#EAEAEA"
            }

            ColorAnimation {
                id: colorAnimation4
                target: rectangle
                property: "color"
                to: "#EAEAEA"
                from: "#2294c6"
            }
        }
        anchors.horizontalCenterOffset: -161
        anchors.horizontalCenter: parent.horizontalCenter
    }

    Text {
        id: title2
        y: 219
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
                from: "#EAEAEA"
            }

            ColorAnimation {
                id: colorAnimation2
                target: rectangle
                property: "color"
                to: "#EAEAEA"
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

    Button {
        id: startButton
        x: 815
        y: 683
        width: 290
        height: 131
        text: qsTr("Start!")
        autoExclusive: false
        autoRepeat: false
        checked: false
        spacing: 6
        wheelEnabled: false
        font.strikeout: false
        topInset: 0
        topPadding: 6
        flat: false
        display: AbstractButton.TextBesideIcon
        icon.color: "#525252"
        font.underline: false
        font.bold: true
        font.italic: false
        font.pointSize: 54
        Connections {
            target: startButton
            function onClicked() { animation.start() }
        }
        checkable: true
    }

    TextField {
        id: nameTextField
        x: 394
        y: 472
        width: 1132
        height: 136
        font.pointSize: 37
        placeholderText: qsTr("Enter your name")
    }
}
