#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <QObject>
#include <QVector3D>
#include <QPointF>

class CameraController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVector3D position READ position WRITE setPosition NOTIFY positionChanged)
    Q_PROPERTY(QVector3D rotation READ rotation WRITE setRotation NOTIFY rotationChanged)
    Q_PROPERTY(float moveSpeed READ moveSpeed WRITE setMoveSpeed NOTIFY moveSpeedChanged)
    Q_PROPERTY(float rotationSpeed READ rotationSpeed WRITE setRotationSpeed NOTIFY rotationSpeedChanged)
    Q_PROPERTY(float zoomSpeed READ zoomSpeed WRITE setZoomSpeed NOTIFY zoomSpeedChanged)

public:
    explicit CameraController(QObject *parent = nullptr);

    QVector3D position() const { return m_position; }
    QVector3D rotation() const { return m_rotation; }
    float moveSpeed() const { return m_moveSpeed; }
    float rotationSpeed() const { return m_rotationSpeed; }
    float zoomSpeed() const { return m_zoomSpeed; }

    Q_INVOKABLE void setPosition(const QVector3D &position);
    Q_INVOKABLE void setRotation(const QVector3D &rotation);
    Q_INVOKABLE void reset();
    Q_INVOKABLE void move(const QVector3D &direction);
    Q_INVOKABLE void rotate(float deltaX, float deltaY);
    Q_INVOKABLE void zoom(float delta);

    void setMoveSpeed(float speed);
    void setRotationSpeed(float speed);
    void setZoomSpeed(float speed);

signals:
    void positionChanged();
    void rotationChanged();
    void moveSpeedChanged();
    void rotationSpeedChanged();
    void zoomSpeedChanged();
    void cameraReset();

private:
    void clampRotation();
    QVector3D getForwardVector() const;
    QVector3D getRightVector() const;
    QVector3D getUpVector() const;

    QVector3D m_position;
    QVector3D m_rotation;
    QVector3D m_initialPosition;
    QVector3D m_initialRotation;
    float m_moveSpeed = 10.0f;
    float m_rotationSpeed = 0.3f;
    float m_zoomSpeed = 20.0f;
};

#endif // CAMERACONTROLLER_H
