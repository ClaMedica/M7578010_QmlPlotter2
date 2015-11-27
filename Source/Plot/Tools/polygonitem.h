#ifndef POLYGONITEM_H
#define POLYGONITEM_H

#include <QQuickItem>
#include <QSGGeometry>
#include <QSGGeometryNode>
#include <QSGFlatColorMaterial>

class PolygonItem : public QQuickItem
{
    Q_OBJECT
    Q_PROPERTY(QString colore READ getColore WRITE setColore)
    Q_PROPERTY(int npunti READ getNumPunti WRITE setNumPunti)

    Q_PROPERTY(QVariantList xpoints WRITE setYpoints)
    Q_PROPERTY(QVariantList ypoints WRITE setXpoints)

public:
    explicit PolygonItem(QQuickItem *parent = 0);

    QString getColore(){return m_colore;}
    void setColore(QString __colore);

    int getNumPunti(){return m_numpoint;}
    void setNumPunti(int __numP){m_numpoint = __numP;}

    void setXpoints(QVariantList __points);
    void setYpoints(QVariantList __points);

signals:

public slots:


protected:
     QSGNode * updatePaintNode(QSGNode * , UpdatePaintNodeData *);

     QSGGeometry *m_geometry;
     QSGFlatColorMaterial *m_material;
     uint m_numpoint;
     QString m_colore;

     QVector<double> m_aXpoints;
     QVector<double> m_aYpoints;
};

#endif // POLYGONITEM_H
