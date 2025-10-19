#include "shapesmodel.h"
#include <QDebug>
#include <QVariant>

ShapesModel::ShapesModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int ShapesModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return m_shapes.size();
}

QVariant ShapesModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_shapes.size())
        return QVariant();

    Shape* shape = m_shapes.at(index.row());
    if (!shape)
        return QVariant();

    switch (role) {
    case TypeRole:
        return shape->type();
    case PositionRole:
        return shape->position();
    case ScaleRole:
        return shape->scale();
    case ColorRole:
        return shape->color();
    case IdRole:
        return shape->id();
    case SelectedRole:
        return shape->selected();
    case Qt::DisplayRole:
        return QString("%1 %2").arg(shape->type()).arg(shape->id());
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> ShapesModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[TypeRole] = "type";
    roles[PositionRole] = "position";
    roles[ScaleRole] = "scale";
    roles[ColorRole] = "color";
    roles[IdRole] = "id";
    roles[SelectedRole] = "selected";
    roles[Qt::DisplayRole] = "display";
    return roles;
}

void ShapesModel::addShape(Shape* shape)
{
    if (!shape) return;

    beginInsertRows(QModelIndex(), m_shapes.size(), m_shapes.size());
    m_shapes.append(shape);
    endInsertRows();

    connect(shape, &Shape::selectedChanged, this, [this, shape]() {
        int index = m_shapes.indexOf(shape);
        if (index != -1) {
            QModelIndex modelIndex = createIndex(index, 0);
            emit dataChanged(modelIndex, modelIndex, {SelectedRole});
        }
    });

    connect(shape, &Shape::scaleChanged, this, [this, shape]() {
        int index = m_shapes.indexOf(shape);
        if (index != -1) {
            QModelIndex modelIndex = createIndex(index, 0);
            emit dataChanged(modelIndex, modelIndex, {ScaleRole});
        }
    });
}

void ShapesModel::removeShape(int index)
{
    if (index < 0 || index >= m_shapes.size())
        return;

    beginRemoveRows(QModelIndex(), index, index);
    Shape* shape = m_shapes.takeAt(index);
    if (shape) {
        shape->deleteLater();
    }
    endRemoveRows();
}

void ShapesModel::clear()
{
    if (m_shapes.isEmpty())
        return;

    beginRemoveRows(QModelIndex(), 0, m_shapes.size() - 1);
    qDeleteAll(m_shapes);
    m_shapes.clear();
    endRemoveRows();
}

void ShapesModel::setSelected(int index, bool selected)
{
    if (index < 0 || index >= m_shapes.size())
        return;

    Shape* shape = m_shapes.at(index);
    if (shape) {
        shape->setSelected(selected);
    }
}

void ShapesModel::clearSelection()
{
    for (Shape* shape : m_shapes) {
        if (shape && shape->selected()) {
            shape->setSelected(false);
        }
    }
}

Shape* ShapesModel::getShape(int index) const
{
    if (index < 0 || index >= m_shapes.size())
        return nullptr;

    return m_shapes.at(index);
}

void ShapesModel::setShapes(const QList<Shape*>& shapes)
{
    beginResetModel();
    m_shapes = shapes;
    endResetModel();
}
