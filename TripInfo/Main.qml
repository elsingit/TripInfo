import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import QtLocation
import QtPositioning


Window {
    width: Qt.platform.os == "android" ? Screen.width : 512
    height: Qt.platform.os == "android" ? Screen.height : 512
    visible: true
    title: map.center + " zoom " + map.zoomLevel.toFixed(3)
           + " min " + map.minimumZoomLevel + " max " + map.maximumZoomLevel
    Plugin {
        id: mapPlugin
        name: "osm"
    }

    Map {
        id: map
        anchors.fill: parent
        plugin: mapPlugin
        center: QtPositioning.coordinate(61.50, 23.76) // Tampere
        zoomLevel: 14
        property geoCoordinate startCentroid

        PinchHandler {
            id: pinch
            target: null
            onActiveChanged: if (active) {
                map.startCentroid = map.toCoordinate(pinch.centroid.position, false)
            }
            onScaleChanged: (delta) => {
                map.zoomLevel += Math.log2(delta)
                map.alignCoordinateToPoint(map.startCentroid, pinch.centroid.position)
            }
            onRotationChanged: (delta) => {
                map.bearing -= delta
                map.alignCoordinateToPoint(map.startCentroid, pinch.centroid.position)
            }
            grabPermissions: PointerHandler.TakeOverForbidden
        }
        WheelHandler {
            id: wheel
            // workaround for QTBUG-87646 / QTBUG-112394 / QTBUG-112432:
            // Magic Mouse pretends to be a trackpad but doesn't work with PinchHandler
            // and we don't yet distinguish mice and trackpads on Wayland either
            acceptedDevices: Qt.platform.pluginName === "cocoa" || Qt.platform.pluginName === "wayland"
                             ? PointerDevice.Mouse | PointerDevice.TouchPad
                             : PointerDevice.Mouse
            rotationScale: 1/120
            property: "zoomLevel"
        }
        DragHandler {
            id: drag
            target: null
            onTranslationChanged: (delta) => map.pan(-delta.x, -delta.y)
        }

        Shortcut {
            enabled: map.zoomLevel < map.maximumZoomLevel
            sequence: StandardKey.ZoomIn
            onActivated: map.zoomLevel = Math.round(map.zoomLevel + 1)
        }
        Shortcut {
            enabled: map.zoomLevel > map.minimumZoomLevel
            sequence: StandardKey.ZoomOut
            onActivated: map.zoomLevel = Math.round(map.zoomLevel - 1)
        }

        Timer {
            id: buttonTimer
            interval: 5 * 60 * 1000 // 5 minutes
            running: true
            repeat: false

            onTriggered: {
                dataButton.visible = true
            }
        }

        Button {
            id: dataButton
            text: "Päivitä data"
            visible: false

            anchors {
                bottom: parent.bottom
                left: parent.left
                margins: 10
            }


            onClicked: {
                visible = false

                // Call functions to update data under her
                roadWorks.updateRoadWorks()
                weatherWarnings.refresh()

                buttonTimer.start()
            }
        }
    }



    Rectangle {
            id: layerPanel
            width: 160
            height: 140
            radius: 8
            color: "#CCFFFFFF"
            border.color: "gray"

            anchors.top: parent.top
            anchors.right: parent.right
            anchors.margins: 10

            Column {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 8

                Label {
                    text: "Näytä kartalla"
                    font.bold: true
                }

                Switch {
                    id: roadWorkSwitch
                    text: "Tietyöt"
                    checked: true
                    onCheckedChanged: {
                        roadWorks.showRoadWorks(checked)
                    }
                }

                Switch {
                    id: weatherSwitch
                    text: "Säävaroitukset"
                    checked: true
                    onCheckedChanged: {
                        weatherWarnings.showWeatherWarnings(checked)
                    }
                }
            }
        }

    Rectangle {
        id: weatherPanel

        width: 200
        height: 100
        radius: 8
        color: "#CCFFFFFF"
        border.color: "gray"

        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 10

        visible: weatherWarnings.visible

        Column {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 8

            Label {
                text: "Säävaroitukset"
                font.bold: true
            }
        }
    }
}
