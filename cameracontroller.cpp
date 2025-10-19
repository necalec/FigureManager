#include "cameracontroller.h"
#include <QtMath>
#include <QDebug>

CameraController::CameraController(QObject *parent)
    : QObject(parent)
    , m_initialPosition(0, 200, 300)
    , m_initialRotation(-30, 0, 0)
{
    reset();
}

void CameraController::setPosition(const QVector3D &position)
{
    if (m_position != position) {
        m_position = position;
        emit positionChanged();
    }
}

void CameraController::setRotation(const QVector3D &rotation)
{
    if (m_rotation != rotation) {
        m_rotation = rotation;
        clampRotation();
        emit rotationChanged();
    }
}

void CameraController::reset()
{
    setPosition(m_initialPosition);
    setRotation(m_initialRotation);

    emit cameraReset();
}

void CameraController::move(const QVector3D &direction)
{
    if (direction.isNull()) return;

    QVector3D transformedDirection;

    QVector3D forward = getForwardVector();
    QVector3D right = getRightVector();
    QVector3D up = getUpVector();

    transformedDirection = forward * direction.z() +
                           right * direction.x() +
                           up * direction.y();

    setPosition(m_position + transformedDirection * m_moveSpeed);
}

void CameraController::rotate(float deltaX, float deltaY)
{
    setRotation(QVector3D(
        m_rotation.x() - deltaY * m_rotationSpeed,
        m_rotation.y() - deltaX * m_rotationSpeed,
        m_rotation.z()
        ));
}

void CameraController::zoom(float delta)
{
    QVector3D forward = getForwardVector();
    setPosition(m_position + forward * delta * m_zoomSpeed);
}

void CameraController::setMoveSpeed(float speed)
{
    if (!qFuzzyCompare(m_moveSpeed, speed)) {
        m_moveSpeed = speed;
        emit moveSpeedChanged();
    }
}

void CameraController::setRotationSpeed(float speed)
{
    if (!qFuzzyCompare(m_rotationSpeed, speed)) {
        m_rotationSpeed = speed;
        emit rotationSpeedChanged();
    }
}

void CameraController::setZoomSpeed(float speed)
{
    if (!qFuzzyCompare(m_zoomSpeed, speed)) {
        m_zoomSpeed = speed;
        emit zoomSpeedChanged();
    }
}

void CameraController::clampRotation()
{
    if (m_rotation.x() < -89) m_rotation.setX(-89);
    if (m_rotation.x() > 89) m_rotation.setX(89);

    if (m_rotation.y() < -180) m_rotation.setY(m_rotation.y() + 360);
    if (m_rotation.y() > 180) m_rotation.setY(m_rotation.y() - 360);
}

QVector3D CameraController::getForwardVector() const
{
    float yaw = qDegreesToRadians(m_rotation.y());
    float pitch = qDegreesToRadians(m_rotation.x());

    return QVector3D(
        qSin(yaw) * qCos(pitch),
        -qSin(pitch),
        qCos(yaw) * qCos(pitch)
        );
}

QVector3D CameraController::getRightVector() const
{
    float yaw = qDegreesToRadians(m_rotation.y());

    return QVector3D(
        qCos(yaw),
        0,
        -qSin(yaw)
        );
}

QVector3D CameraController::getUpVector() const
{
    return QVector3D(0, 1, 0);
}
