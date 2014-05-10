#include "dcursor.h"

DCursor::DCursor(QQuickItem *parent) :
    QQuickItem(parent)
{
    // Definisco la geometria del mio cursore
    m_geometry=new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 12);
    m_geometry->setLineWidth(2);
    m_geometry->setDrawingMode(GL_POLYGON);

    m_material = new QSGFlatColorMaterial;
    m_material->setColor(QColor(255, 0, 0));

    m_npoints=5;
    m_dim=10;

    m_p=new QPointF[m_npoints];
    m_p[0].setX(0);
    m_p[0].setY(0);

//    m_p[1].setX(10);
//    m_p[1].setY(0);

//    m_p[2].setX(15);
//    m_p[2].setY(5);

//    m_p[3].setX(40);
//    m_p[3].setY(5);

    m_p[1].setX(35);
    m_p[1].setY(0);

    m_p[2].setX(60);
    m_p[2].setY(10);

    m_p[3].setX(35);
    m_p[3].setY(20);

//    m_p[7].setX(40);
//    m_p[7].setY(15);

//    m_p[8].setX(15);
//    m_p[8].setY(15);

//    m_p[9].setX(10);
//    m_p[9].setY(20);

    m_p[4].setX(0);
    m_p[4].setY(20);

//    m_p[11].setX(5);
//    m_p[11].setY(10);

    setFlag(ItemHasContents, true);

}

void DCursor::setOrientation(bool __b)
{
    if(__b!=m_orientation)
    {
        m_orientation=__b;
        emit orientationChanged();
    }
}

void DCursor::setValue(double __d)
{
    if(__d!=m_value)
    {
        m_value=__d;
        emit valueChanged();
    }
}

QSGNode *DCursor::updatePaintNode(QSGNode *oldNode, QQuickItem::UpdatePaintNodeData *)
{
    QSGGeometryNode *node = 0;

    if (!oldNode) {
        node = new QSGGeometryNode;

        node->setGeometry(m_geometry);
        node->setMaterial(m_material);


    } else {
        node = static_cast<QSGGeometryNode *>(oldNode);
    }

    QRectF bounds = boundingRect();
    QSGGeometry::Point2D *vertices = m_geometry->vertexDataAsPoint2D();
    for (int i = 0; i < m_npoints; ++i) {

        QPointF pos = m_p[i]*m_dim;

        float x = bounds.x() + pos.x();
        float y = bounds.y() + pos.y();

        vertices[i].set(x, y);
    }
    node->markDirty(QSGNode::DirtyGeometry);

    return node;
}
