import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick3D
import SceneEditor 1.0

ApplicationWindow {
    visible: true
    width: 1000
    height: 700
    title: "FigureManager"

    SceneManager {
        id: sceneManager
    }

    CameraController {
        id: cameraController

        onCameraReset: {
            mainInputHandler.forceActiveFocus()
        }
    }

    Item {
        id: mainInputHandler
        anchors.fill: parent
        focus: true

        Component.onCompleted: {
            forceActiveFocus()
        }

        Keys.onPressed: function(event) {
            var direction = Qt.vector3d(0, 0, 0)

            if (event.key === Qt.Key_Up) direction = Qt.vector3d(0, 0, -1)
            else if (event.key === Qt.Key_Down) direction = Qt.vector3d(0, 0, 1)
            else if (event.key === Qt.Key_Left) direction = Qt.vector3d(-1, 0, 0)
            else if (event.key === Qt.Key_Right) direction = Qt.vector3d(1, 0, 0)
            else return

            if (cameraController) {
                cameraController.move(direction)
                event.accepted = true
            }
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        ControlPanel {
            Layout.preferredWidth: 250
            Layout.fillHeight: true
            sceneManager: sceneManager
            onFocusRequested: {
                mainInputHandler.forceActiveFocus()
            }
        }

        Scene3DView {
            id: scene3DView
            Layout.fillWidth: true
            Layout.fillHeight: true
            sceneManager: sceneManager
            cameraController: cameraController

            MouseArea {
                anchors.fill: parent
                property point lastMousePos: Qt.point(0, 0)
                acceptedButtons: Qt.LeftButton

                onPressed: function(mouse) {
                    lastMousePos = Qt.point(mouse.x, mouse.y)
                    mainInputHandler.forceActiveFocus()

                    if (scene3DView.view3D) {
                        var pickResult = scene3DView.view3D.pick(mouse.x, mouse.y);
                        if (pickResult.objectHit) {
                            var hitModel = pickResult.objectHit;
                            if (hitModel.shapeIndex !== undefined) {
                                sceneManager.selectShape(hitModel.shapeIndex);
                            }
                        } else {
                            sceneManager.clearSelection();
                        }
                    }
                }

                onPositionChanged: function(mouse) {
                    if (pressed && cameraController) {
                        var deltaX = mouse.x - lastMousePos.x
                        var deltaY = mouse.y - lastMousePos.y
                        cameraController.rotate(deltaX, deltaY)
                        lastMousePos = Qt.point(mouse.x, mouse.y)
                    }
                }

                onWheel: function(wheel) {
                    if (cameraController) {
                        var zoomDirection = wheel.angleDelta.y > 0 ? -1 : 1
                        cameraController.zoom(zoomDirection)
                        mainInputHandler.forceActiveFocus()
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        mainInputHandler.forceActiveFocus()
    }

    onActiveChanged: {
        if (active) {
            mainInputHandler.forceActiveFocus()
        }
    }
}
