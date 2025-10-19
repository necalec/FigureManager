#ifndef SHAPESMODEL_H
#define SHAPESMODEL_H

#include <QAbstractListModel>
#include <QList>
#include "shape.h"

class ShapesModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum ShapeRoles {
        TypeRole = Qt::UserRole + 1,
        PositionRole,
        ScaleRole,
        ColorRole,
        IdRole,
        SelectedRole
    };

    explicit ShapesModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Public API
    Q_INVOKABLE void addShape(Shape* shape);
    Q_INVOKABLE void removeShape(int index);
    Q_INVOKABLE void clear();
    Q_INVOKABLE void setSelected(int index, bool selected);
    Q_INVOKABLE void clearSelection();
    Q_INVOKABLE Shape* getShape(int index) const;

    void setShapes(const QList<Shape*>& shapes);
    const QList<Shape*>& shapes() const { return m_shapes; }

private:
    QList<Shape*> m_shapes;
};

#endif // SHAPESMODEL_H
