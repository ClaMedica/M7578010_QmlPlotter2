#include "polygonitem.h"

PolygonItem::PolygonItem(QQuickItem *parent):
    QQuickItem(parent)
{
    m_colore="transparent";
    m_material = new QSGFlatColorMaterial;
    m_material->setColor(QColor(m_colore));

}

void PolygonItem::setYpoints(QVariantList __points)
{
   for (int i=0; i<__points.length(); i++)
       m_aYpoints.append(__points[i].toDouble());
}

void PolygonItem::setXpoints(QVariantList __points)
{
    m_numpoint = __points.length();
    // Definisco la geometria del mio cursore
    m_geometry=new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(),m_numpoint);
    m_geometry->setLineWidth(1);
    m_geometry->setDrawingMode(GL_POLYGON);


   for (int i=0; i<__points.length(); i++)
       m_aXpoints.append(__points[i].toDouble());
}

void PolygonItem::setColore(QString __colore)
{
    if(__colore!=m_colore)
    {
        m_colore=__colore;
        update();
    }
}

QSGNode *PolygonItem::updatePaintNode(QSGNode *oldNode, QQuickItem::UpdatePaintNodeData *)
{
    QSGGeometryNode *node = 0;

    if (!oldNode) {
        node = new QSGGeometryNode;

        m_material->setColor(m_colore);
        node->setGeometry(m_geometry);
        node->setMaterial(m_material);


    } else {
        node = static_cast<QSGGeometryNode *>(oldNode);
    }

    QRectF bounds = boundingRect();
    QSGGeometry::Point2D *vertices = m_geometry->vertexDataAsPoint2D();
    for (int i = 0; i < m_numpoint; ++i) {

        QPointF pos;
        pos.setX(m_aXpoints.at(i));
        pos.setY(m_aYpoints.at(i));

        float x = bounds.x() + pos.x();
        float y = bounds.y() + pos.y();
        vertices[i].set(x, y);
    }

    node->markDirty(QSGNode::DirtyGeometry);

    return node;
}
