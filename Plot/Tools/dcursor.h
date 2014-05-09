#ifndef DCURSOR_H
#define DCURSOR_H

#include <QQuickItem>
#include <QSGGeometry>
#include <QSGGeometryNode>
#include <QSGFlatColorMaterial>

/*
 * Questo è il mio oggetto cursore  per il grafico
 * sarà un qualcosa con una freccia e una linea molto semplice
 * ma facilmente modificabile per renderlo più carino
 */


class DCursor : public QQuickItem
{
    Q_OBJECT

    Q_PROPERTY( bool orientation READ orientation WRITE setOrientation NOTIFY orientationChanged)
    Q_PROPERTY( double value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit DCursor(QQuickItem *parent = 0);

    bool orientation(){return m_orientation;}
    void setOrientation(bool __b);

    qreal value(){return m_value;}
    void setValue(double __d);

signals:

    void orientationChanged();
    void valueChanged();

public slots:

protected:
    QSGNode * updatePaintNode(QSGNode * , UpdatePaintNodeData *);
    //void geometryChanged(const QRectF & __newGeometry, const QRectF & __oldGeometry);

    QSGGeometry *m_geometry;
    QSGFlatColorMaterial *m_material;
    bool m_orientation;
    qreal m_value;
    int m_npoints;
    int m_dim;
    QPointF *m_p;

};

#endif // DCURSOR_H
