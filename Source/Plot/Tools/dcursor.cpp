#include "dcursor.h"

DCursor::DCursor(QQuickItem *parent) :
    QQuickItem(parent)
{
    m_npoints = 6;
    // Definisco la geometria del mio cursore
    m_geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), m_npoints);
    m_geometry->setLineWidth(1);
    m_geometry->setDrawingMode(GL_TRIANGLES);

    m_material = new QSGFlatColorMaterial;
    m_colore = "red";
    m_number = 1;
    m_material->setColor(QColor(m_colore));
    m_value=0;

    m_p = new QPointF[m_npoints];
    m_p[0].setX(20.0);
    m_p[0].setY(0.0);

    m_p[1].setX(0.0);
    m_p[1].setY(10.0);

    m_p[2].setX(10.0);
    m_p[2].setY(10.0);

    m_p[3].setX(10.0);
    m_p[3].setY(10.0);

    m_p[4].setX(20.0);
    m_p[4].setY(20.0);

    m_p[5].setX(0.0);
    m_p[5].setY(10.0);

    setFlag(ItemHasContents, true);
}

void DCursor::setOrientation(bool __b)
{
    if(__b != m_orientation)
    {
        m_orientation = __b;
        emit orientationChanged();
        update();
    }
}

void DCursor::setValue(double __d)
{
    if(__d != m_value)
    {
        m_value = __d;
        emit valueChanged();
        update();
    }
}

void DCursor::setNumber(double __n)
{
    if(__n != m_number)
    {
        m_number = __n;
        switch(m_number)
        {
        case 1: m_colore = "white"; break;
        case 2: m_colore = "red"; break;
        case 3: m_colore = "green"; break;
        case 4: m_colore = "blue"; break;
        case 5: m_colore = "cyan"; break;
        case 6: m_colore = "magenta"; break;
        case 7: m_colore = "yellow"; break;
        case 8: m_colore = "gray"; break;
        default: break;
        }

        emit numberChanged();
        update();
    }
}

void DCursor::setColore(QString __s)
{
    if(__s != m_colore)
    {
        m_colore = __s;
        emit coloreChanged();
        update();
    }
}

void DCursor::setLocked(bool __l)
{
    if(__l != m_locked)
    {
        m_locked = __l;
        emit lockedChanged();
        update();
    }
}

QSGNode *DCursor::updatePaintNode(QSGNode *oldNode, QQuickItem::UpdatePaintNodeData *)
{
    QSGGeometryNode *node = 0;

    if (!oldNode) {
        node = new QSGGeometryNode;

        m_material->setColor(m_colore);
        node->setGeometry(m_geometry);
        node->setMaterial(m_material);
    }
    else {
        node = static_cast<QSGGeometryNode *>(oldNode);
    }

    QRectF bounds = boundingRect();
    QSGGeometry::Point2D *vertices = m_geometry->vertexDataAsPoint2D();
    for (int i = 0; i < m_npoints; ++i) {
        QPointF pos = m_p[i];

        float x = bounds.x() + pos.x();
        float y = bounds.y() + pos.y();        
        vertices[i].set(x, y);
    }

    node->markDirty(QSGNode::DirtyGeometry);

    return node;
}
