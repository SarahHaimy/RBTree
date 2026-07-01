import QtQuick
import QtQuick.Controls
import QtQuick.Shapes
import NodeCraftApp

Item {
    width: 1920
    height: 1080


    Rectangle {
        id: rectangle
        x: 0
        y: 0
        width: 1920
        height: 1080
        color: "#AEDEFC"
        radius: 0

        Rectangle {
            id: node2
            x: 757
            y: 283
            width: 90
            height: 90
            color: "#ff0000"
            radius: 1000
        }

        RoundButton {
            id: leftRotateButton
            x: 527
            y: 700
            width: 150
            height: 150
            opacity: 1
            text: "LR"
            checkable: false
            font.underline: false
            font.italic: false
            font.bold: true
            font.pointSize: 40
            icon.color: "#0080ff"
            highlighted: false
            flat: false
        }

        Button {
            id: recolorButton
            x: 757
            y: 720
            width: 406
            height: 111
            opacity: 1
            text: qsTr("Recolor")
            highlighted: false
            font.pointSize: 35
            font.bold: true
        }

        TabButton {
            id: leaderboardTabButton
            x: 1400
            y: 36
            width: 402
            height: 85
            text: qsTr("Leaderboard")
            font.bold: true
            font.pointSize: 31
        }

        Label {
            id: label
            x: 72
            y: 163
            width: 254
            height: 64
            text: qsTr("Current Score: 0")
            verticalAlignment: Text.AlignVCenter
            font.pointSize: 26
        }

        Rectangle {
            id: node3
            x: 1171
            y: 431
            width: 90
            height: 90
            color: "#000000"
            radius: 1000
        }

        Rectangle {
            id: node1
            x: 915
            y: 110
            width: 90
            height: 90
            color: "#000000"
            radius: 1000
        }


        Rectangle {
            id: node4
            x: 866
            y: 449
            width: 90
            height: 90
            color: "#000000"
            radius: 1000
        }

        Rectangle {
            id: node5
            x: 661
            y: 449
            width: 90
            height: 90
            color: "#000000"
            radius: 1000
        }

        Rectangle {
            id: node6
            x: 1061
            y: 283
            width: 90
            height: 90
            color: "#ff0000"
            radius: 1000
        }

        Shape {
                anchors.fill: parent
                ShapePath {
                    strokeWidth: 2
                    strokeColor: "black"
                    fillColor: "transparent"
                    startX: node1.x + node1.width / 2
                    startY: node1.y + node1.height
                    PathLine {
                        x: node2.x + node2.width / 2
                        y: node2.y
                    }
                }
            }

        RoundButton {
            id: rightRotateButton
            x: 1231
            y: 706
            width: 150
            height: 150
            opacity: 1
            text: "RR"
            icon.color: "#0080ff"
            highlighted: false
            font.underline: false
            font.pointSize: 40
            font.italic: false
            font.bold: true
            flat: false
            checkable: false
        }

        TabButton {
            id: leaderboardTabButton1
            x: 69
            y: 36
            width: 262
            height: 82
            text: qsTr(" Home")
            icon.height: 35
            icon.width: 35
            icon.source: "../../../Users/Mohab/Desktop/SWProject/TBS/RBTree/NodeCraftApp/resources/images/home.png"
            font.pointSize: 31
            font.bold: true
        }

        Button {
            id: validateButton
            x: 1382
            y: 883
            width: 472
            height: 95
            opacity: 1
            text: qsTr("Validate!")
            highlighted: false
            font.pointSize: 35
            font.bold: true

            background: Rectangle {
                        color: "#1FF081"      // Button background color
                        radius: 10              // Rounded corners
                        border.color: "black"    // Border color
                        border.width: 3         // Border thickness
            }

        }



    }

}
