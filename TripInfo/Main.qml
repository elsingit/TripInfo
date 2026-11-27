
import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import QtLocation
import QtPositioning

Window {
    id: window

    width: Qt.platform.os === "android" ? Screen.width : 512
    height: Qt.platform.os === "android" ? Screen.height : 512

    visible: true
    title: "TripInfo"

    Plugin {
        id: mapPlugin
        name: "osm"

        PluginParameter { name: "osm.useragent"; value: "TripInfo/1.0" }
        PluginParameter { name: "osm.mapping.providersrepository.disabled"; value: true }
        PluginParameter { name: "osm.mapping.custom.host"; value: "https://tile.openstreetmap.org/" }
    }

    Map {
        id: map

        anchors.fill: parent
        plugin: mapPlugin
        activeMapType: supportedMapTypes[supportedMapTypes.length - 1]

        center: QtPositioning.coordinate(61.50, 23.76)
        zoomLevel: 14

        // Route selection
        property bool selectingRoute: false
        property bool startFound: false
        property bool routeFound: false
        property int warningCount: 0
        property int roadWorkCount: 0

        property var routeStart:
            QtPositioning.coordinate(0, 0)

        property var routeDestination:
            QtPositioning.coordinate(61.50, 23.76)

        property var startCentroid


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

        // Location of roadworks
        MapItemView {
            id: roadWorkRoute
            model: roadWorks ? roadWorks.roadWorkList : []

            delegate: MapItemGroup {
                id: workGroup
                property var work: modelData

                MapItemView {
                    model: workGroup.work.lines

                    delegate: MapPolyline {
                        path: modelData          // one line = a list of coordinates

                        line.width: 5
                        line.color: "orange"

                        visible: roadWorkSwitch.checked
                    }
                }
            }
        }

        // Clickable icon for each roadwork
        MapItemView {
            id: roadWorkIcon
            model: roadWorks ? roadWorks.roadWorkList : []

            delegate: MapQuickItem {
                coordinate: modelData.coordinates[0]

                anchorPoint.x: 12
                anchorPoint.y: 12

                visible: roadWorkSwitch.checked

                sourceItem: Rectangle {
                    width: 24
                    height: 24

                    radius: 12
                    color: "#FB8C00"
                    border.color: "black"

                    Text {
                        anchors.centerIn: parent
                        text: "🚧"
                    }
                }

                TapHandler {
                    onTapped: {
                        roadWorkPopup.roadWork = modelData
                        roadWorkPopup.open()
                    }
                }
            }
        }

        // Route finding
        TapHandler {
            enabled: map.selectingRoute
            acceptedButtons: Qt.LeftButton

            onTapped: (eventPoint, button) => {
                let coord = map.toCoordinate(eventPoint.position, false)

                if (!map.startFound) {
                    map.routeStart = coord
                    map.startFound = true
                    instructionText.text = "Klikkaa määränpäätä kartalta"
                } else {
                    map.routeDestination = coord
                    map.calculateRoute()
                }
            }
        }

        // Route calculations
        RouteModel {
            id: routeModel

            plugin: map.plugin

            query: RouteQuery {
                id: routeQuery
            }

            onStatusChanged: {
                if (status === RouteModel.Ready) {

                    if (count > 0) {
                        console.log("Route calculated!")

                        map.selectingRoute = false
                        map.startFound = false

                        let route = get(0)

                        console.log(
                            "Distance:",
                            route.distance,
                            "meters"
                        )

                        console.log(
                            "Travel time:",
                            route.travelTime,
                            "seconds"
                        )
                    } else {
                        console.log("No route found")
                    }
                }

                if (status === RouteModel.Error) {
                    console.log("Route calculation failed")
                }

                if (status === RouteModel.Ready) {
                    map.roadWorkCount = roadWorks.countRoadWorksOnRoute(get(0).path);
                    map.warningCount = weatherWarnings.getWarningAmount();
                    map.routeFound = true;
                    console.log("Roadworks on route:",
                    map.roadWorkCount)
                }
            }
        }

        // Show route

        MapItemView {
            model: routeModel

            delegate: MapRoute {
                route: routeData

                line.color: "#1976D2"
                line.width: 6

                smooth: true
                opacity: 0.85
            }
        }

        // Route calculation
        function calculateRoute() {

            routeQuery.clearWaypoints()

            routeQuery.addWaypoint(routeStart)
            routeQuery.addWaypoint(routeDestination)

            routeQuery.travelModes =
                RouteQuery.CarTravel

            routeQuery.routeOptimizations =
                RouteQuery.FastestRoute

            routeModel.update()

            map.center = routeDestination
        }

        Rectangle {
            id: routeState

            anchors {
                horizontalCenter: parent.horizontalCenter
                bottom: parent.bottom
                bottomMargin: 15
            }
            color: "#FFEFF4"
            radius: 8
            border.color: "gray"

            width: routeStateContent.implicitWidth + 30
            height: routeStateContent.implicitHeight + 20
            visible: map.routeFound

            Column {
                id: routeStateContent

                anchors.centerIn: parent
                spacing: 5

                Text {
                    text: {
                        if (map.warningCount === 0 && map.roadWorkCount === 0)
                            return "Ajomukavuus on hyvä :)"
                        else if (map.warningCount < 2 && map.roadWorkCount < 2)
                            return "Ajomukavuus on ok."
                        return "Ajomukavuus on huono :("
                    }
                }

                Text {
                    text: "Reitillä on " + map.roadWorkCount
                          + " kpl tietöitä.\nReitillä on "
                          + map.warningCount + " kpl säävaroituksia."
                }
            }
        }

        // Data update timer
        Timer {
            id: buttonTimer

            interval: 5 * 60 * 1000
            running: true
            repeat: false

            onTriggered: {
                dataButton.visible = true
            }
        }

        // Data update button
        RoundButton {
            id: dataButton

            text: "Päivitä data"
            visible: false

            background: Rectangle {
                radius: 8
                color: "#FFEFF4"
                border.color: "gray"
            }

            anchors {
                bottom: parent.bottom
                left: parent.left
                margins: 10
            }

            onClicked: {
                visible = false

                roadWorks.updateRoadWorks()
                weatherWarnings.refresh()

                buttonTimer.start()
            }
        }

        // Button for starting to find route.
        RoundButton {
            id: findRouteButton

            text: "Etsi reitti"

            background: Rectangle {
                radius: 8
                color: "#FFEFF4"
                border.color: "gray"
            }

            visible: map.selectingRoute
                 ? false
                 : true

            anchors {
                bottom: parent.bottom
                right: parent.right
                margins: 10
            }

            onClicked: {
                map.startFound = false
                instructionText.text = "Klikkaa aloituspiste kartalta"
                map.selectingRoute = true
                map.routeFound = false
            }
        }

        // Instructions for finding route.
        Rectangle {
            id: routeInstruction

            anchors {
                horizontalCenter: parent.horizontalCenter
                bottom: parent.bottom
                bottomMargin: 15
            }
            color: "#FFEFF4"
            radius: 8
            border.color: "gray"

            width: instructionText.implicitWidth + 30
            height: 40
            visible: map.selectingRoute

            Text {
                id: instructionText
                anchors.centerIn: parent
                text: "Klikkaa aloituspiste kartalta"
            }
        }

        // Warnings and roadwork choices
        Rectangle {
            id: layerPanel

            width: 200
            height: 140

            radius: 8
            color: "#FFEFF4"
            border.color: "gray"

            anchors {
                top: parent.top
                right: parent.right
                margins: 10
            }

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
                color: "#FFEFF4"
                border.color: "gray"

                Label {
                    id: emptyLabel
                    anchors.fill: parent
                    anchors.margins: 8
                    verticalAlignment: Text.AlignVCenter
                    elide: Text.ElideRight
                    color: "black"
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

    // Popup for more information about roadworks
    Popup {
        id: roadWorkPopup
        property var roadWork: ({})

        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(460, parent.width - 40)
        height: Math.min(contentColumn.implicitHeight + 30, parent.height - 40)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

        ScrollView {
            anchors.fill: parent
            contentWidth: availableWidth

            Column {
                id: contentColumn
                width: roadWorkPopup.width - 40
                spacing: 8

                Label {
                    width: parent.width
                    text: roadWorkPopup.roadWork.title || ""
                    font.bold: true
                    font.pixelSize: 18
                    wrapMode: Text.Wrap
                }
                Label {
                    width: parent.width
                    text: "Kuvaus: " + roadWorkPopup.roadWork.desc
                    wrapMode: Text.Wrap
                }
                Label {
                    width: parent.width
                    visible: roadWorkPopup.roadWork.names !== undefined && roadWorkPopup.roadWork.names.length > 0
                    text: "Tiedot: " + (roadWorkPopup.roadWork.names ? roadWorkPopup.roadWork.names.join(", ") : "")
                    wrapMode: Text.Wrap
                }
                Label {
                    width: parent.width
                    text: "Työn tyyppi: " + roadWorkPopup.roadWork.workDesc
                    wrapMode: Text.Wrap
                }
                Label {
                    width: parent.width
                    text: "Alue: " + roadWorkPopup.roadWork.alertCLocation
                    wrapMode: Text.Wrap
                }

                Label {
                    width: parent.width
                    visible: !!roadWorkPopup.roadWork.directionDesc
                    text: "Suunta: " + roadWorkPopup.roadWork.directionDesc
                    wrapMode: Text.Wrap
                }
                Label {
                    width: parent.width
                    text: "Alkaa: " + roadWorkPopup.roadWork.startTime
                          + "\nPäättyy: " + roadWorkPopup.roadWork.endTime
                    wrapMode: Text.Wrap
                }
                Label {
                    width: parent.width
                    visible: !!roadWorkPopup.roadWork.weekday
                    text: "Päivät: " + (roadWorkPopup.roadWork.weekday ? roadWorkPopup.roadWork.weekday.join(", ") : "")
                    wrapMode: Text.Wrap
                }
                Label {
                    width: parent.width
                    text: "Data päivitetty: " + roadWorkPopup.roadWork.updateTime
                    wrapMode: Text.Wrap
                }
                Button {
                    text: "Sulje"
                    onClicked: roadWorkPopup.close()
                }
            }
        }
    }
}

