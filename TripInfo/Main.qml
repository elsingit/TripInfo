import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import QtLocation
import QtPositioning


Window {
    width: Qt.platform.os === "android" ? Screen.width : 512
    height: Qt.platform.os === "android" ? Screen.height : 512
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

    Column {
        id: warningBanner
        visible: weatherWarnings.visible
        spacing: 6
        width: Math.min(150, parent.width - layerPanel.width - 40)

        anchors {
            top: parent.top
            left: parent.left
            margins: 10
        }

        function severityColor(s) {
            switch (s) {
            case "Extreme":  return "#BA2622"
            case "Severe":   return "#FB8C00"
            case "Moderate": return "#EDCC5F"
            default:         return "#CCFFFFFF"
            }
        }

        Rectangle {
            visible: warningRepeater.count === 0
            width: Math.min(emptyLabel.implicitWidth + 24, warningBanner.parent.width - layerPanel.width - 40)
            height: 40
            radius: 8
            color: "#424242"
            border.color: "gray"

            Label {
                id: emptyLabel
                anchors.fill: parent
                anchors.margins: 8
                verticalAlignment: Text.AlignVCenter
                elide: Text.ElideRight
                font.bold: true
                color: "white"
                text: "Ei voimassa olevia säävaroituksia"
            }
        }

        Repeater {
            id: warningRepeater
            model: weatherWarnings.warningList

            delegate: Rectangle {
                required property var modelData

                width: warningBanner.width
                height: 40
                radius: 8
                color: warningBanner.severityColor(modelData.severity)
                border.color: "gray"

                Label {
                    anchors.fill: parent
                    anchors.margins: 8
                    verticalAlignment: Text.AlignVCenter
                    elide: Text.ElideRight
                    font.bold: true
                    color: "black"
                    text: modelData.event || modelData.headline
                }

                TapHandler {
                    onTapped: {
                        detailPopup.warning = modelData
                        detailPopup.open()
                    }
                }
            }
        }
    }

    Popup {
        id: detailPopup
        property var warning: ({})

        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(460, parent.width - 40)
        height: Math.min(500, parent.height - 40)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

        function fmt(d) {
            return d && !isNaN(d.getTime()) ? Qt.formatDateTime(d, "d.M.yyyy hh:mm") : "-"
        }

        ScrollView {
            anchors.fill: parent
            clip: true

            Column {
                width: detailPopup.width - 40
                spacing: 8

                Label {
                    width: parent.width
                    text: detailPopup.warning.headline || ""
                    font.bold: true
                    font.pixelSize: 18
                    wrapMode: Text.Wrap
                }
                Label {
                    text: "Vakavuus: " + detailPopup.warning.severity
                    wrapMode: Text.Wrap
                    width: parent.width
                }
                Label {
                    text: "Alkaa: " + detailPopup.fmt(detailPopup.warning.onset)
                          + "\nPäättyy: " + detailPopup.fmt(detailPopup.warning.expires)
                }
                Label {
                    width: parent.width
                    text: detailPopup.warning.description || ""
                    wrapMode: Text.Wrap
                }
                Label {
                    width: parent.width
                    visible: !!detailPopup.warning.instruction
                    text: "Ohjeet: " + detailPopup.warning.instruction
                    wrapMode: Text.Wrap
                }
                Label {
                    text: "Varoitus annettu: " + detailPopup.fmt(detailPopup.warning.sent)
                }
                Button {
                    text: "Sulje"
                    onClicked: detailPopup.close()
                }
            }
        }
    }
}
