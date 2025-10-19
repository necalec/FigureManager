#ifndef SHAPE_H
#define SHAPE_H

#include <QObject>
#include <QVector3D>
#include <QColor>
#include <QString>

class Shape : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString type READ type CONSTANT)
    Q_PROPERTY(QVector3D position READ position CONSTANT)
    Q_PROPERTY(QVector3D scale READ scale WRITE setScale NOTIFY scaleChanged)
    Q_PROPERTY(QColor color READ color CONSTANT)
    Q_PROPERTY(int id READ id CONSTANT)
    Q_PROPERTY(bool selected READ selected WRITE setSelected NOTIFY selectedChanged)

public:
    explicit Shape(const QString &type, const QVector3D &position,
                   const QVector3D &scale, const QColor &color, int id,
                   QObject *parent = nullptr);

    QString type() const { return m_type; }
    QVector3D position() const { return m_position; }
    QVector3D scale() const { return m_scale; }
    QColor color() const { return m_color; }
    int id() const { return m_id; }
    bool selected() const { return m_selected; }

    void setSelected(bool selected);
    void setScale(const QVector3D &scale);

signals:
    void selectedChanged();
    void scaleChanged();

private:
    QString m_type;
    QVector3D m_position;
    QVector3D m_scale;
    QColor m_color;
    int m_id;
    bool m_selected = false;
};

#endif // SHAPE_H
