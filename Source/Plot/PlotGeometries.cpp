#include "PlotGeometries.h"

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
LineGeometryBase::LineGeometryBase():
    QSGGeometryNode(),
    m_geometry(QSGGeometry::defaultAttributes_Point2D(), 0),
    m_lineWidth(1),
    m_stipplePattern(0x5555),
    m_stippleFactor(3),
    m_stippleEn(false)
{

}
bool LineGeometryBase::setColor( const QColor & __color )
{
    if(m_material.color() == __color)
        return false;
    m_material.setColor(__color);
    markDirty(QSGNode::DirtyMaterial);
    return true;
}

bool  LineGeometryBase::setLineWidth(double __width)
{
    if(__width <= 0)
        __width = 1;
    if ( m_lineWidth == __width)
        return false;
    m_lineWidth = __width;
    m_geometry.setLineWidth(m_lineWidth);
    markDirty(QSGNode::DirtyGeometry);
    return true;
}

bool LineGeometryBase::stippleEnable(bool __en, uint __factor)
{
    m_stippleEn = __en;
//    if(__en)
//    {
//        m_stippleFactor = __factor;
//        glEnable(GL_LINE_STIPPLE);
//        glLineStipple(m_stippleFactor,m_stipplePattern);
//    }else
//    {
//        glDisable(GL_LINE_STIPPLE);
//        glEnable(GL_LINE_SMOOTH);
//    }
    return true;
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
PlotNode1D::PlotNode1D() : LineGeometryBase()
{
    m_geometry.setDrawingMode(GL_LINE_STRIP);
    m_geometry.setLineWidth(m_lineWidth);
    //m_geometry.setVertexDataPattern(QSGGeometry::DynamicPattern);

    setGeometry(&m_geometry);
    setMaterial(&m_material);
}

void PlotNode1D::setData( double * __pData, int __count )
{
    if (m_geometry.vertexCount() != __count)
        m_geometry.allocate(__count);

    QSGGeometry::Point2D *pVertices = m_geometry.vertexDataAsPoint2D();

    for (int idx = 0; idx < __count; ++idx)
        pVertices[idx].set( (double) idx, __pData[idx] );

    markDirty(QSGNode::DirtyGeometry);
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
PlotNode2D::PlotNode2D() : LineGeometryBase()
{
    m_geometry.setDrawingMode(GL_LINE_STRIP);
    m_geometry.setLineWidth(m_lineWidth);
    //m_geometry.setVertexDataPattern(QSGGeometry::DynamicPattern);

    setGeometry(&m_geometry);
    setMaterial(&m_material);
}

void PlotNode2D::setData( double * __pxData, double * __pyData, int __count )
{
    if (m_geometry.vertexCount() != __count)
        m_geometry.allocate(__count);

    QSGGeometry::Point2D *vertices = m_geometry.vertexDataAsPoint2D();

    for (int idx = 0; idx < __count; ++idx)
        vertices[idx].set( __pxData[idx], __pyData[idx] );

    markDirty(QSGNode::DirtyGeometry);
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
PlotGrid2DGeometry::PlotGrid2DGeometry() : LineGeometryBase()
{
    m_geometry.setDrawingMode(GL_LINES);
    m_geometry.setLineWidth(m_lineWidth);
    //m_geometry.setVertexDataPattern(QSGGeometry::DynamicPattern);

    setGeometry(&m_geometry);
    setMaterial(&m_material);
}

void PlotGrid2DGeometry::setData( double * __pxData, double * __pyData, int __count)
{
    if (m_geometry.vertexCount() != __count)
        m_geometry.allocate(__count);

    QSGGeometry::Point2D *vertices = m_geometry.vertexDataAsPoint2D();

    for (int idx = 0; idx < __count; ++idx)
        vertices[idx].set( __pxData[idx], __pyData[idx] );

    markDirty(QSGNode::DirtyGeometry);
}


