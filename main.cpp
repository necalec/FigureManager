#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

#include "scenemanager.h"
#include "cameracontroller.h"
#include "shape.h"
#include "shapesmodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQuickStyle::setStyle("Universal");

    qmlRegisterType<SceneManager>("SceneEditor", 1, 0, "SceneManager");
    qmlRegisterType<CameraController>("SceneEditor", 1, 0, "CameraController");
    qmlRegisterType<Shape>("SceneEditor", 1, 0, "Shape");
    qmlRegisterType<ShapesModel>("SceneEditor", 1, 0, "ShapesModel");

    QQmlApplicationEngine engine;

    const QUrl url(u"qrc:/main.qml"_qs);

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
        &app, []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}
