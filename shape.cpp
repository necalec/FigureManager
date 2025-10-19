#include "shape.h"
#include <QDebug>

Shape::Shape(const QString &type, const QVector3D &position,
             const QVector3D &scale, const QColor &color, int id,
             QObject *parent)
    : QObject(parent)
    , m_type(type)
    , m_position(position)
    , m_scale(scale)
    , m_color(color)
    , m_id(id)
    , m_selected(false)
{
}

void Shape::setSelected(bool selected)
{
    if (m_selected != selected) {
        m_selected = selected;
        emit selectedChanged();
    }
}

void Shape::setScale(const QVector3D &scale)
{
    if (m_scale != scale) {
        m_scale = scale;
        emit scaleChanged();
    }
}
