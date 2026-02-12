import QtQuick 2.15
import QtQuick.Controls 2.15
import QtLocation
import QtPositioning
import QtQuick.Layouts
ApplicationWindow {
    visible: true
    width: 1024
    height: 768
    id: root
    title: "Family Locator"
    property bool isLoggedIn: false
    property string mode: ""
    property var safeZones: []
    property real currentLat:0
    property real currentLon:0
    property bool hasLocation: false

    ListModel { id:notificationModel }
    ListModel { id:safeZonesModel }

    // PAGINA LOGIN
    Rectangle {
        anchors.fill: parent
        color: "lightblue"
        visible: !isLoggedIn

        Rectangle {
            width: 320
            height: 200
            radius: 12
            color: "lightblue"
            anchors.centerIn: parent

            Column {
                anchors.centerIn: parent
                spacing: 12

                Text {
                    text: "Family Locator and Safety Network"
                    font.pixelSize: 22
                    horizontalAlignment: Text.AlignHCenter
                }

                TextField {
                    id: loginUser
                    width: 220
                    placeholderText: "Username"
                    background: Rectangle {
                        color: "white"
                        radius: 6
                        border.color: "#888"
                        border.width: 1
                    }
                    color: "black"
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                Button {
                    text: "Login"
                    width: 220
                    anchors.horizontalCenter: parent.horizontalCenter
                    onClicked: {
                        console.log("Login clicked:", loginUser.text)
                        networkManager.login(loginUser.text)
                    }
                    background: Rectangle { color: "white"; radius: 6 }
                    contentItem: Text {
                        text: parent.text
                        color: "black"
                        font.pixelSize: 16
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }

            }
        }
    }

    // PAGINA PRINCIPALA
    Column {
        anchors.fill: parent
        spacing: 0
        visible: isLoggedIn
        Map {
            id: map
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.topMargin: 50
            plugin: Plugin { name: "osm" }
            center: QtPositioning.coordinate(46.0, 25.0) // centrul romaniei
            zoomLevel: 7

            MapItemView{
                model: safeZonesModel
                delegate: MapCircle{
                    property real r: radius
                    center: QtPositioning.coordinate(lat,lon)
                    //radius: radius
                    radius: Math.max(r, 5000)
                    color: "#55FF0000"
                    border.color: "red"
                    border.width: 2
                }
            }
            MapCircle {
                visible: hasLocation
                center: QtPositioning.coordinate(currentLat, currentLon)
                radius: 500            // ca sa se vada mai bine
                color: "#550000FF"
                border.color: "blue"
                border.width: 2
            }


        }
        Rectangle{
            id: topBar
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 50
            color: "lightblue"
            z: 10


        RowLayout {
            anchors.fill: parent
            spacing: 6
            anchors.margins: 4
            Button {
                text: "Update Location";
                onClicked: mode = "location"
                background: Rectangle {
                        color: "white"
                        radius: 6
                    }
                    contentItem: Text {
                        text: parent.text
                        color: "black"
                        font.pixelSize: 14
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
            }
            Button {
                text: "Add Zone";
                onClicked: mode = "zone"
                background: Rectangle {
                        color: "white"
                        radius: 6
                    }
                    contentItem: Text {
                        text: parent.text
                        color: "black"
                        font.pixelSize: 14
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }}
            Button {
                text: "Alert";
                onClicked: networkManager.sendAlert("Help!")
                background: Rectangle {
                        color: "white"
                        radius: 6
                    }
                    contentItem: Text {
                        text: parent.text
                        color: "black"
                        font.pixelSize: 14
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }}
            Button {
                text: "Logout";
                onClicked: {
                    networkManager.logout()
                    root.isLoggedIn = false
                }
                background: Rectangle {
                        color: "white"
                        radius: 6
                    }
                    contentItem: Text {
                        text: parent.text
                        color: "black"
                        font.pixelSize: 14
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
            }
            Item{
                Layout.fillWidth: true
            }
               Row { // Zoom și Pan
                   spacing: 2
                   Row {
                       spacing: 2
                       Button { text: "+"; width: 40; height: 40; onClicked: map.zoomLevel=Math.min(map.zoomLevel+1,20)
                           background: Rectangle {
                                   color: "white"
                                   radius: 6
                               }
                           contentItem: Text {
                               text: parent.text
                               color: "black"
                               font.pixelSize: 14
                               horizontalAlignment: Text.AlignHCenter
                               verticalAlignment: Text.AlignVCenter
                           }}
                       Button { text: "-"; width: 40; height: 40; onClicked: map.zoomLevel=Math.max(map.zoomLevel-1,2)
                           background: Rectangle {
                                   color: "white"
                                   radius: 6
                               }
                           contentItem: Text {
                               text: parent.text
                               color: "black"
                               font.pixelSize: 14
                               horizontalAlignment: Text.AlignHCenter
                               verticalAlignment: Text.AlignVCenter
                           }}
                       Button { text: "↑"; width: 40; height: 40; onClicked: map.center.latitude += 0.1
                           background: Rectangle {
                                   color: "white"
                                   radius: 6
                               }
                           contentItem: Text {
                               text: parent.text
                               color: "black"
                               font.pixelSize: 14
                               horizontalAlignment: Text.AlignHCenter
                               verticalAlignment: Text.AlignVCenter
                           }}
                       Button { text: "←"; width: 40; height: 40; onClicked: map.center.longitude -= 0.1
                           background: Rectangle {
                                   color: "white"
                                   radius: 6
                               }
                           contentItem: Text {
                               text: parent.text
                               color: "black"
                               font.pixelSize: 14
                               horizontalAlignment: Text.AlignHCenter
                               verticalAlignment: Text.AlignVCenter
                           }}
                       Button { text: "→"; width: 40; height: 40; onClicked: map.center.longitude += 0.1
                           background: Rectangle {
                                   color: "white"
                                   radius: 6
                               }
                           contentItem: Text {
                               text: parent.text
                               color: "black"
                               font.pixelSize: 14
                               horizontalAlignment: Text.AlignHCenter
                               verticalAlignment: Text.AlignVCenter
                           }}
                       Button { text: "↓"; width: 40; height: 40; onClicked: map.center.latitude -= 0.1
                           background: Rectangle {
                                   color: "white"
                                   radius: 6
                               }
                           contentItem: Text {
                               text: parent.text
                               color: "black"
                               font.pixelSize: 14
                               horizontalAlignment: Text.AlignHCenter
                               verticalAlignment: Text.AlignVCenter
                           }}
                   }
               }


        }

    }
        Rectangle {
               width: parent.width
               height: 80
               color: "lightblue"
               visible: mode === "location"
                anchors.top: topBar.bottom
                z:20

               Row {
                   spacing: 10
                    anchors.horizontalCenter: parent.horizontalCenter

                   TextField {
                       id: latField
                       width: 100
                       placeholderText: "Latitude"
                       background: Rectangle { color: "white"; radius: 4 }
                       color: "black"
                   }

                   TextField {
                       id: lonField
                       width: 100
                       placeholderText: "Longitude"
                       background: Rectangle { color: "white"; radius: 4 }
                       color: "black"
                   }

                   Button {
                       text: "Send"
                       onClicked: {
                           networkManager.updateLocation(parseFloat(latField.text), parseFloat(lonField.text))
                           mode = ""
                       }

                       background: Rectangle { color: "white"; radius: 6 }
                       contentItem: Text { text: parent.text; color: "black"; font.pixelSize: 12; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                   }
                   Button {
                            text: "Back"
                            visible: mode === "location"
                            onClicked: mode = ""
                            background: Rectangle { color: "white"; radius: 6 }
                            contentItem: Text {
                                text: parent.text
                                color: "black"
                                font.pixelSize: 12
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                }
                            }
                    }
           }
        Rectangle {
                width: parent.width
                height: 120
                color: "lightblue"
                visible: mode === "zone"
                anchors.top: topBar.bottom
                z: 20
                Column {
                    spacing: 5
                    anchors.horizontalCenter: parent.horizontalCenter

                    Row {
                        spacing: 10
                        TextField { id: zoneLat; width: 100; color: "black"; placeholderText: "Latitude"; background: Rectangle { color: "white"; radius: 4 } }
                        TextField { id: zoneLon; width: 100;color: "black"; placeholderText: "Longitude"; background: Rectangle { color: "white"; radius: 4 } }
                        TextField { id: zoneRadius; width: 100;color: "black"; placeholderText: "Radius"; background: Rectangle { color: "white"; radius: 4 } }
                        Button { text: "Add";
                            onClicked: { networkManager.addZone(parseFloat(zoneLat.text), parseFloat(zoneLon.text), parseFloat(zoneRadius.text)); mode = "" }
                            background: Rectangle { color: "white"; radius: 6 }
                            contentItem: Text { text: parent.text; color: "black"; font.pixelSize: 12; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                        }
                        Button {
                                            text: "Back"
                                            visible: mode === "zone"
                                            onClicked: mode = ""
                                            background: Rectangle { color: "white"; radius: 6 }
                                            contentItem: Text {
                                                text: parent.text
                                                color: "black"
                                                font.pixelSize: 12
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                    }

                }
            }

    }
    Column {
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        width: parent.width
        spacing: 6
        z: 999

        Repeater {
            model: notificationModel

            delegate: Rectangle {
                width: parent.width
                height: 32
                radius: 4

                color: type === "error"   ? "#CCFF0000" :
                       type === "success" ? "#CC00AA00" :
                                            "lightblue"


                Text {
                    anchors.centerIn: parent
                    text: message
                    color: "black"
                    font.pixelSize: 15
                    font.bold: true
                }

                Timer {
                    interval: 5000
                    running: true
                    repeat: false
                    onTriggered: notificationModel.remove(index)
                }
            }
        }
    }


    // CONEXIUNI
    Connections {
        target: networkManager
        onLoginSucceeded: {
            notificationModel.append({message: "Login succeded", type: "success"})
            isLoggedIn = true
            networkManager.requestSafeZones()
        }
        onSafeZonesReceived: function(zones){
            safeZonesModel.clear()

            // Romania
            var minLat = 43.6, maxLat = 48.7
            var minLon = 20.3, maxLon = 29.7

            for(var i=0; i<zones.length; i++){
                var z = zones[i]
                safeZonesModel.append({lat: z.lat, lon: z.lon, radius: z.radius})
            }

            map.center = QtPositioning.coordinate((minLat + maxLat)/2, (minLon + maxLon)/2)

            var latSpan = maxLat - minLat
            var lonSpan = maxLon - minLon
            var span = Math.max(latSpan, lonSpan)
            if(span > 0)
                map.zoomLevel = 2 + Math.log2(180/span)

            console.log("Zones added to model:", safeZonesModel.count)
        }


        onDisconnected: {
            notificationModel.append({message:"Logout succeded", type:"success"})
            isLoggedIn = false
        }
        onAlertReceived: {
            notificationModel.append({message: msg, type:"error"})
        }

        onInfoMessage: {
            notificationModel.append({message: msg, type:"info"})
        }

        onErrorMessage: {
            notificationModel.append({message: msg, type: "error"})
        }
        onLocationUpdated: function(lat,lon){
            currentLat=lat
            currentLon=lon
            hasLocation=true
            map.center=QtPositioning.coordinate(lat,lon)
            map.zoomLevel=16
        }
    }
}
