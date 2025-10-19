import QtQuick
import QtQuick.Controls
import QtQuick3D
import SceneEditor 1.0

Rectangle {
    property var sceneManager
    property var cameraController
    property alias view3D: view3D

    color: "transparent"

    View3D {
        id: view3D
        anchors.fill: parent

        environment: SceneEnvironment {
            clearColor: "skyblue"
            backgroundMode: SceneEnvironment.Color
        }

        PerspectiveCamera {
            id: camera
            position: cameraController ? cameraController.position : Qt.vector3d(0, 0, 0)
            eulerRotation: cameraController ? cameraController.rotation : Qt.vector3d(0, 0, 0)
        }

        DirectionalLight {
            eulerRotation.x: -30
            eulerRotation.y: -70
        }

        Repeater3D {
            id: shapesRepeater
            model: sceneManager ? sceneManager.shapesModel : null

            delegate: Node {
                id: shapeNode
                position: model.position
                scale: model.scale

                Model {
                    id: shapeModel
                    pickable: true
                    property int shapeIndex: index

                    source: {
                        switch(model.type) {
                            case "Cube": return "#Cube"
                            case "Sphere": return "#Sphere"
                            case "Cylinder": return "#Cylinder"
                            case "Cone": return "#Cone"
                            default: return "#Cube"
                        }
                    }

                    materials: PrincipledMaterial {
                        baseColor: model.selected ? Qt.lighter(model.color, 1.5) : model.color
                        roughness: model.selected ? 0.3 : 0.5
                        specularAmount: model.selected ? 1.0 : 0.5
                    }
                }

                Model {
                    visible: model.selected
                    source: shapeModel.source
                    scale: Qt.vector3d(1.1, 1.1, 1.1)
                    materials: PrincipledMaterial {
                        baseColor: "yellow"
                        roughness: 0.1
                        specularAmount: 1.0
                        opacity: 0.3
                    }
                }
            }
        }
    }

    Button {
        id: resetCameraButton
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 10
        text: "Сброс камеры"
        z: 1000
        font.pixelSize: 12
        font.bold: true

        onClicked: {
            if (cameraController) {
                cameraController.reset()
                resetCameraButton.focus = false
            }
        }
    }
}
