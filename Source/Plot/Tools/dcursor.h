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

    Q_PROPERTY(bool orientation READ orientation WRITE setOrientation NOTIFY orientationChanged)
    Q_PROPERTY(double value READ value WRITE setValue NOTIFY valueChanged)
    Q_PROPERTY(uint number READ number WRITE setNumber NOTIFY numberChanged)
    Q_PROPERTY(QString colore READ colore WRITE setColore NOTIFY coloreChanged)
    Q_PROPERTY(bool locked READ locked WRITE setLocked NOTIFY lockedChanged)
public:
    explicit DCursor(QQuickItem *parent = 0);

    bool orientation(){return m_orientation;}
    void setOrientation(bool __b);

    double value(){return m_value;}
    void setValue(double __d);

    uint number(){return m_number;}
    void setNumber(double __n);

    QString colore(){return m_colore;}
    void setColore(QString __s);

    bool locked(){return m_locked;}
    void setLocked(bool __l);

signals:

    void orientationChanged();
    void valueChanged();
    void numberChanged();
    void coloreChanged();
    void lockedChanged();

public slots:

protected:
    QSGNode * updatePaintNode(QSGNode * , UpdatePaintNodeData *);
    //void geometryChanged(const QRectF & __newGeometry, const QRectF & __oldGeometry);

    QSGGeometry *m_geometry;
    QSGFlatColorMaterial *m_material;
    bool m_orientation;
    double m_value;
    uint m_number;
    QString m_colore;
    bool m_locked;
private:
    int m_npoints;    
    QPointF *m_p;

};

#endif // DCURSOR_H
