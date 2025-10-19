import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import SceneEditor 1.0

Rectangle {
    property var sceneManager

    signal focusRequested()

    color: "#f0f0f0"
    border.color: "#cccccc"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        Button {
            Layout.fillWidth: true
            text: "Добавить фигуру..."
            font.bold: true
            onClicked: {
                shapeDialog.open()
                parent.parent.focusRequested()
            }
        }

        Button {
            Layout.fillWidth: true
            text: "Добавить Куб"
            onClicked: {
                sceneManager.addShape("Cube", 1, 1.0, 0)
                parent.parent.focusRequested()
            }
        }

        Button {
            Layout.fillWidth: true
            text: "Добавить Сферу"
            onClicked: {
                sceneManager.addShape("Sphere", 1, 1.0, 0)
                parent.parent.focusRequested()
            }
        }

        Button {
            Layout.fillWidth: true
            text: "Добавить Цилиндр"
            onClicked: {
                sceneManager.addShape("Cylinder", 1, 1.0, 2.0)
                parent.parent.focusRequested()
            }
        }

        Button {
            Layout.fillWidth: true
            text: "Добавить Конус"
            onClicked: {
                sceneManager.addShape("Cone", 1, 1.0, 2.0)
                parent.parent.focusRequested()
            }
        }

        Label {
            text: "Фигуры на сцене:"
            font.bold: true
        }

        ListView {
            id: shapesList
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: sceneManager.shapesModel
            clip: true
            spacing: 2

            delegate: Rectangle {
                id: delegateItem
                width: shapesList.width
                height: 30

                color: model.selected ? "#90CAF9" : (index % 2 === 0 ? "#ffffff" : "#f8f8f8")
                border.color: model.selected ? "#2196F3" : "#eeeeee"
                border.width: model.selected ? 2 : 1

                Rectangle {
                    width: 16
                    height: 16
                    radius: 8
                    color: model.color
                    anchors.left: parent.left
                    anchors.leftMargin: 8
                    anchors.verticalCenter: parent.verticalCenter
                }

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 32
                    anchors.right: settingsButton.left
                    anchors.rightMargin: 5
                    text: (typeof model.type !== 'undefined' ? model.type : "") + " " + (typeof model.id !== 'undefined' ? model.id : "")
                    font.pixelSize: 12
                    font.bold: model.selected
                    elide: Text.ElideRight
                }

                Button {
                    id: settingsButton
                    width: 24
                    height: 24
                    anchors.right: deleteButton.left
                    anchors.rightMargin: 5
                    anchors.verticalCenter: parent.verticalCenter
                    text: "..."
                    font.pixelSize: 10
                    font.bold: true
                    contentItem: Text {
                        text: settingsButton.text
                        font: settingsButton.font
                        color: "black"
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    onClicked: {
                        var shape = sceneManager.shapesModel.getShape(index)
                        if (shape) {
                            editShapeDialog.shape = shape
                            editShapeDialog.open()
                            parent.parent.parent.parent.focusRequested()
                        }
                    }
                }

                Button {
                    id: deleteButton
                    width: 24
                    height: 24
                    anchors.right: parent.right
                    anchors.rightMargin: 8
                    anchors.verticalCenter: parent.verticalCenter
                    text: "×"
                    font.pixelSize: 14
                    font.bold: true
                    onClicked: {
                        sceneManager.removeShape(index)
                    }
                }

                MouseArea {
                    anchors.left: parent.left
                    anchors.right: settingsButton.left
                    anchors.verticalCenter: parent.verticalCenter
                    height: parent.height
                    onClicked: {
                        sceneManager.selectShape(index)
                    }
                }
            }
        }

        Button {
            Layout.fillWidth: true
            text: "Очистить сцену"
            onClicked: {
                sceneManager.clearScene()
                parent.parent.focusRequested()
            }
        }

        Button {
            Layout.fillWidth: true
            text: "Снять выделение"
            onClicked: {
                sceneManager.clearSelection()
                parent.parent.focusRequested()
            }
        }
        Button {
            Layout.fillWidth: true
            text: "Сохранить"
            onClicked: {
                saveFileDialog.open()
                parent.parent.focusRequested()
            }
        }

        Button {
            Layout.fillWidth: true
            text: "Загрузить"
            onClicked: {
                loadFileDialog.open()
                parent.parent.focusRequested()
            }
        }
    }

    FileDialog {
        id: saveFileDialog
        title: "Сохранить"
        currentFolder: "file:///" + Qt.resolvedUrl("saves").toString()
        nameFilters: ["JSON files (*.json)"]
        defaultSuffix: "json"
        fileMode: FileDialog.SaveFile

        onAccepted: {
            var fileName = selectedFile.toString().split("/").pop()
            sceneManager.saveScene(fileName)
        }
    }

    FileDialog {
        id: loadFileDialog
        title: "Загрузить"
        currentFolder: "file:///" + Qt.resolvedUrl("saves").toString()
        nameFilters: ["JSON files (*.json)"]
        fileMode: FileDialog.OpenFile

        onAccepted: {
            var fileName = selectedFile.toString().split("/").pop()
            sceneManager.loadScene(fileName)
        }
    }

    ShapeDialog {
        id: shapeDialog
        onShapeRequested: function(type, count, param1, param2) {
            sceneManager.addShape(type, count, param1, param2);
            parent.focusRequested()
        }
    }

    EditShapeDialog {
        id: editShapeDialog
        onShapeUpdated: function(type, param1, param2) {
            if (sceneManager && editShapeDialog.shape) {
                sceneManager.updateShape(editShapeDialog.shape, param1, param2)
            }
            parent.focusRequested()
        }
    }
}

