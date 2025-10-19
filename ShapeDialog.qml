import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: root
    title: "Добавить фигуру"
    modal: true
    standardButtons: Dialog.Ok | Dialog.Cancel
    width: 300
    height: 420

    signal shapeRequested(string type, int count, real param1, real param2)

    property string currentShape: "Cube"

    ColumnLayout {
        anchors.fill: parent
        spacing: 15

        Label {
            text: "Тип фигуры:"
            font.bold: true
            Layout.fillWidth: true
        }

        ComboBox {
            id: shapeCombo
            Layout.fillWidth: true
            model: ["Cube", "Sphere", "Cylinder", "Cone"]
            currentIndex: 0
            onCurrentTextChanged: root.currentShape = currentText
        }

        Label {
            text: "Количество: " + countSlider.value
            font.bold: true
            Layout.fillWidth: true
        }

        Slider {
            id: countSlider
            Layout.fillWidth: true
            from: 1
            to: 10
            value: 1
            stepSize: 1
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 5
            visible: root.currentShape === "Cube"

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
            visible: root.currentShape === "Sphere"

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
            visible: root.currentShape === "Cylinder"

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
            visible: root.currentShape === "Cone"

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

        switch(root.currentShape) {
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

        root.shapeRequested(root.currentShape, countSlider.value, param1, param2)
    }
}
