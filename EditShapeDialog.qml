import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: root
    title: "Настройки фигуры"
    modal: true
    standardButtons: Dialog.Ok | Dialog.Cancel
    width: 300
    height: 300

    property var shape
    signal shapeUpdated(string type, real param1, real param2)

    onOpened: {
        if (shape) {
            switch(shape.type) {
                case "Cube":
                    cubeSizeSlider.value = shape.scale.x
                    break
                case "Sphere":
                    sphereRadiusSlider.value = shape.scale.x
                    break
                case "Cylinder":
                    cylinderRadiusSlider.value = shape.scale.x
                    cylinderHeightSlider.value = shape.scale.y
                    break
                case "Cone":
                    coneRadiusSlider.value = shape.scale.x
                    coneHeightSlider.value = shape.scale.y
                    break
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 15

        Label {
            text: "Тип фигуры: " + (shape ? shape.type : "")
            font.bold: true
            Layout.fillWidth: true
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 5
            visible: shape ? shape.type === "Cube" : false

            Label {
                text: "Размер куба: " + cubeSizeSlider.value.toFixed(1)
                font.bold: true
                Layout.fillWidth: true
            }

            Slider {
                id: cubeSizeSlider
                Layout.fillWidth: true
                from: 0.5
                to: 5.0
                value: 1.0
                stepSize: 0.1
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 5
            visible: shape ? shape.type === "Sphere" : false

            Label {
                text: "Радиус сферы: " + sphereRadiusSlider.value.toFixed(1)
                font.bold: true
                Layout.fillWidth: true
            }

            Slider {
                id: sphereRadiusSlider
                Layout.fillWidth: true
                from: 0.5
                to: 3.0
                value: 1.0
                stepSize: 0.1
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 5
            visible: shape ? shape.type === "Cylinder" : false

            Label {
                text: "Радиус цилиндра: " + cylinderRadiusSlider.value.toFixed(1)
                font.bold: true
                Layout.fillWidth: true
            }

            Slider {
                id: cylinderRadiusSlider
                Layout.fillWidth: true
                from: 0.5
                to: 3.0
                value: 1.0
                stepSize: 0.1
            }

            Label {
                text: "Высота цилиндра: " + cylinderHeightSlider.value.toFixed(1)
                font.bold: true
                Layout.fillWidth: true
            }

            Slider {
                id: cylinderHeightSlider
                Layout.fillWidth: true
                from: 0.5
                to: 5.0
                value: 2.0
                stepSize: 0.1
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 5
            visible: shape ? shape.type === "Cone" : false

            Label {
                text: "Радиус конуса: " + coneRadiusSlider.value.toFixed(1)
                font.bold: true
                Layout.fillWidth: true
            }

            Slider {
                id: coneRadiusSlider
                Layout.fillWidth: true
                from: 0.5
                to: 3.0
                value: 1.0
                stepSize: 0.1
            }

            Label {
                text: "Высота конуса: " + coneHeightSlider.value.toFixed(1)
                font.bold: true
                Layout.fillWidth: true
            }

            Slider {
                id: coneHeightSlider
                Layout.fillWidth: true
                from: 0.5
                to: 5.0
                value: 2.0
                stepSize: 0.1
            }
        }
    }

    onAccepted: {
        var param1 = 1.0
        var param2 = 0

        if (shape) {
            switch(shape.type) {
                case "Cube":
                    param1 = cubeSizeSlider.value
                    break
                case "Sphere":
                    param1 = sphereRadiusSlider.value
                    break
                case "Cylinder":
                    param1 = cylinderRadiusSlider.value
                    param2 = cylinderHeightSlider.value
                    break
                case "Cone":
                    param1 = coneRadiusSlider.value
                    param2 = coneHeightSlider.value
                    break
            }

            root.shapeUpdated(shape.type, param1, param2)
        }
    }
}
