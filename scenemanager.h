#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include <QObject>
#include <QVector3D>
#include <QColor>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <future>
#include <sstream>
#include <QTimer>
#include <QStringList>
#include "shape.h"
#include "shapesmodel.h"

struct ShapeData {
    QString type;
    QVector3D position;
    QVector3D scale;
    QColor color;
    int id;
};

class SceneManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(ShapesModel* shapesModel READ shapesModel CONSTANT)

public:
    explicit SceneManager(QObject *parent = nullptr);
    ~SceneManager();

    Q_INVOKABLE void addShape(const QString &type, int count,
                              float param1, float param2 = 0);
    Q_INVOKABLE void removeShape(int index);
    Q_INVOKABLE void clearScene();
    Q_INVOKABLE void selectShape(int index);
    Q_INVOKABLE void clearSelection();
    Q_INVOKABLE QStringList getSavedScenes();
    Q_INVOKABLE void updateShape(Shape* shape, float param1, float param2);

public:
    ShapesModel* shapesModel() const { return m_shapesModel; }

public slots:
    void saveScene(const QString &filename);
    void loadScene(const QString &filename);

signals:
    void shapesChanged();
    void errorOccurred(const QString &message);
    void sceneSaved(const QString &filename);
    void sceneLoaded(const QString &filename);

private:
    void createShapesInMainThread(const std::vector<ShapeData>& shapesData);
    QVector3D generateRandomPosition() const;
    QVector3D calculateScale(const QString &type, float param1, float param2) const;
    QColor generateRandomColor() const;
    QString getThreadId();

    ShapesModel* m_shapesModel;
    std::atomic<int> m_nextId{1};
    QTimer* m_creationTimer;
    std::vector<ShapeData> m_pendingShapes;
};

#endif // SCENEMANAGER_H
