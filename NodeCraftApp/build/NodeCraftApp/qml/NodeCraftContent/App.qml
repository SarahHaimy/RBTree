import QtQuick 2.15
import QtQuick.Controls 2.15
import NodeCraftApp

ApplicationWindow {
    id: window
    visible: true
    width: 1920
    height: 1080
    title: "NodeCraftApp"

    Loader {
                id: firstPageLoader
                anchors.fill: parent
                source: "firstPage.qml"

                // Scale loaded Rectangle to fit the window
                onLoaded: {
                    if (item) {
                        item.width = window.width
                        item.height = window.height
                        // Optional: scale content proportionally
                        item.scale = Math.min(window.width / item.width, window.height / item.height)
                    }

                    console.log("Loaded item:", item)
                    console.log("item width:", item.width, "height:", item.height)
                }
            }
}
