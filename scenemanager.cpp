#include "scenemanager.h"
#include <QRandomGenerator>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>
#include <algorithm>
#include <future>
#include <thread>
#include <sstream>
#include <QDir>

SceneManager::SceneManager(QObject *parent)
    : QObject(parent)
    , m_shapesModel(new ShapesModel(this))
    , m_creationTimer(new QTimer(this))
{
    m_creationTimer->setSingleShot(true);
    connect(m_creationTimer, &QTimer::timeout, this, [this]() {
        if (!m_pendingShapes.empty()) {
            createShapesInMainThread(m_pendingShapes);
            m_pendingShapes.clear();
        }
    });
}

SceneManager::~SceneManager()
{
    m_creationTimer->stop();
}

QString SceneManager::getThreadId()
{
    std::stringstream ss;
    ss << std::this_thread::get_id();
    return QString::fromStdString(ss.str());
}

void SceneManager::addShape(const QString &type, int count, float param1, float param2)
{
    if (count <= 0) return;

    int totalThreads = std::min(count, 10);
    if (totalThreads < 1) totalThreads = 1;

    int baseBatchSize = count / totalThreads;
    int remaining = count % totalThreads;

    int startId = m_nextId.fetch_add(count);

    using FutureResult = std::pair<std::vector<ShapeData>, std::vector<std::pair<QString, int>>>;
    std::vector<std::future<FutureResult>> futures;

    int startIndex = 0;
    for (int i = 0; i < totalThreads; ++i) {
        int batchSize = baseBatchSize + (i < remaining ? 1 : 0);
        if (batchSize <= 0) continue;

        auto future = std::async(std::launch::async, [this, type, startIndex, batchSize, param1, param2, startId, count]() {
            QString threadId = getThreadId();
            std::vector<std::pair<QString, int>> threadResults;
            std::vector<ShapeData> shapesData;
            shapesData.reserve(batchSize);

            int currentStartId = startId + startIndex;

            for (int j = 0; j < batchSize; ++j) {
                ShapeData data;
                data.type = type;
                data.position = generateRandomPosition();
                data.scale = calculateScale(type, param1, param2);
                data.color = generateRandomColor();
                data.id = currentStartId + j;
                shapesData.push_back(data);

                threadResults.push_back({threadId, data.id});
            }

            return std::make_pair(shapesData, threadResults);
        });

        futures.push_back(std::move(future));
        startIndex += batchSize;
    }

    std::thread([this, futures = std::move(futures), count]() mutable {
        std::vector<ShapeData> allShapesData;
        allShapesData.reserve(count);

        for (auto& future : futures) {
            try {
                auto result = future.get();
                auto& shapesData = result.first;
                auto& threadResults = result.second;

                for (const auto& threadResult : threadResults) {
                    qDebug().noquote() << threadResult.first << threadResult.second;
                }

                allShapesData.insert(allShapesData.end(), shapesData.begin(), shapesData.end());
            } catch (const std::exception& e) {
                qWarning() << "Ошибка:" << e.what();
            }
        }

        std::sort(allShapesData.begin(), allShapesData.end(),
                  [](const ShapeData& a, const ShapeData& b) {
                      return a.id < b.id;
                  });

        QMetaObject::invokeMethod(this, [this, shapesData = std::move(allShapesData)]() {
            for (const auto& data : shapesData) {
                auto shape = new Shape(data.type, data.position, data.scale, data.color, data.id, this);
                m_shapesModel->addShape(shape);
            }
            emit shapesChanged();
        });

    }).detach();
}
void SceneManager::createShapesInMainThread(const std::vector<ShapeData>& shapesData)
{

    auto sortedData = shapesData;
    std::sort(sortedData.begin(), sortedData.end(),
              [](const ShapeData& a, const ShapeData& b) {
                  return a.id < b.id;
              });

    for (const auto& data : sortedData) {
        auto shape = new Shape(data.type, data.position, data.scale, data.color, data.id, this);
        m_shapesModel->addShape(shape);
    }

    QStringList order;
    auto shapes = m_shapesModel->shapes();
    for (auto shape : shapes) {
        order << QString::number(shape->id());
    }

    emit shapesChanged();
}

void SceneManager::removeShape(int index)
{
    m_shapesModel->removeShape(index);
}

void SceneManager::clearScene()
{
    m_creationTimer->stop();
    m_pendingShapes.clear();
    m_shapesModel->clear();
    m_nextId = 1;
    emit shapesChanged();
}

void SceneManager::saveScene(const QString &filename)
{
    QDir dir;
    if (!dir.exists("saves")) {
        if (!dir.mkpath("saves")) {
            emit errorOccurred("Cannot create saves directory");
            return;
        }
    }

    QString filePath = "saves/" + filename;
    if (!filePath.endsWith(".json")) {
        filePath += ".json";
    }

    QJsonObject sceneData;

    QJsonArray shapesArray;
    auto shapes = m_shapesModel->shapes();
    for (auto shape : shapes) {
        QJsonObject shapeJson;

        shapeJson["type"] = shape->type();
        shapeJson["id"] = shape->id();

        shapeJson["position_x"] = shape->position().x();
        shapeJson["position_y"] = shape->position().y();
        shapeJson["position_z"] = shape->position().z();

        shapeJson["scale_x"] = shape->scale().x();
        shapeJson["scale_y"] = shape->scale().y();
        shapeJson["scale_z"] = shape->scale().z();

        shapeJson["color_red"] = shape->color().redF();
        shapeJson["color_green"] = shape->color().greenF();
        shapeJson["color_blue"] = shape->color().blueF();
        shapeJson["color_alpha"] = shape->color().alphaF();

        shapesArray.append(shapeJson);
    }

    sceneData["shapes"] = shapesArray;
    sceneData["version"] = "1.0";
    sceneData["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    sceneData["total_shapes"] = shapes.size();

    QJsonDocument doc(sceneData);
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        emit errorOccurred("Cannot save file: " + filePath);
        return;
    }
    file.write(doc.toJson());
    file.close();

    emit sceneSaved(filePath);
    qDebug() << "Scene saved:" << filePath << "with" << shapes.size() << "shapes";
}

void SceneManager::loadScene(const QString &filename)
{
    QString filePath = filename;
    if (!filePath.startsWith("saves/")) {
        filePath = "saves/" + filename;
    }
    if (!filePath.endsWith(".json")) {
        filePath += ".json";
    }

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        emit errorOccurred("Cannot open file: " + filePath);
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        emit errorOccurred("Invalid JSON file: " + filePath);
        return;
    }

    QJsonObject sceneData = doc.object();

    clearScene();

    if (sceneData.contains("shapes")) {
        QJsonArray shapesArray = sceneData["shapes"].toArray();
        int loadedCount = 0;

        for (const QJsonValue &shapeValue : shapesArray) {
            QJsonObject shapeJson = shapeValue.toObject();

            QString type = shapeJson["type"].toString();
            int id = shapeJson["id"].toInt();

            Shape* shape = new Shape(type,
                                     QVector3D(
                                         shapeJson["position_x"].toDouble(),
                                         shapeJson["position_y"].toDouble(),
                                         shapeJson["position_z"].toDouble()
                                         ),
                                     QVector3D(
                                         shapeJson["scale_x"].toDouble(),
                                         shapeJson["scale_y"].toDouble(),
                                         shapeJson["scale_z"].toDouble()
                                         ),
                                     QColor::fromRgbF(
                                         shapeJson["color_red"].toDouble(),
                                         shapeJson["color_green"].toDouble(),
                                         shapeJson["color_blue"].toDouble(),
                                         shapeJson["color_alpha"].toDouble()
                                         ),
                                     id,
                                     this
                                     );

            m_shapesModel->addShape(shape);
            loadedCount++;
        }

        qDebug() << "Scene loaded:" << filePath << "with" << loadedCount << "shapes";
    } else {
        emit errorOccurred("No shapes data found in file");
        return;
    }

    emit sceneLoaded(filePath);
    emit shapesChanged();
}

QStringList SceneManager::getSavedScenes()
{
    QStringList scenes;
    QDir dir("saves");
    if (dir.exists()) {
        QStringList filters;
        filters << "*.json";
        dir.setNameFilters(filters);
        dir.setSorting(QDir::Time);
        scenes = dir.entryList(QDir::Files);

        for (int i = 0; i < scenes.size(); ++i) {
            scenes[i] = "saves/" + scenes[i];
        }
    }
    return scenes;
}

QVector3D SceneManager::generateRandomPosition() const
{
    auto generator = QRandomGenerator::global();
    return QVector3D(
        generator->bounded(400.0f) - 200.0f,
        generator->bounded(100.0f),
        generator->bounded(400.0f) - 200.0f
        );
}

QVector3D SceneManager::calculateScale(const QString &type, float param1, float param2) const
{
    if (type == "Cube") {
        return QVector3D(param1, param1, param1);
    } else if (type == "Sphere") {
        return QVector3D(param1, param1, param1);
    } else if (type == "Cylinder") {
        return QVector3D(param1, param2, param1);
    } else if (type == "Cone") {
        return QVector3D(param1, param2, param1);
    }
    return QVector3D(1, 1, 1);
}

QColor SceneManager::generateRandomColor() const
{
    auto generator = QRandomGenerator::global();
    return QColor::fromRgbF(
        generator->bounded(1.0f),
        generator->bounded(1.0f),
        generator->bounded(1.0f)
        );
}

void SceneManager::selectShape(int index)
{
    m_shapesModel->clearSelection();
    m_shapesModel->setSelected(index, true);
}

void SceneManager::clearSelection()
{
    m_shapesModel->clearSelection();
}

void SceneManager::updateShape(Shape* shape, float param1, float param2)
{
    if (!shape) return;

    QVector3D newScale = calculateScale(shape->type(), param1, param2);
    shape->setScale(newScale);
}
