#include "PlotTransforms.h"

Plot2DBaseTransformNode::Plot2DBaseTransformNode():
    m_width(1.0),
    m_height(1.0),
    m_xScaling(1.0),
    m_yScaling(1.0),
    m_xMax(100),
    m_xMin(0),
    m_yMax(100),
    m_yMin(0)
{}
bool Plot2DBaseTransformNode::setSize( qreal __width, qreal __height )
{
    if (__width == m_width && __height == m_height)
        return false;
    m_width = __width;
    m_height = __height;
    updateTransform();
    return true;
}

bool Plot2DBaseTransformNode::setScaling( qreal __xScaling, qreal __yScaling )
{
    if(m_xScaling == __xScaling && m_yScaling == __yScaling)
        return false;
    m_xScaling = __xScaling;
    m_yScaling = __yScaling;
    updateTransform();
    return true;
}

bool Plot2DBaseTransformNode::setOffset(qreal __xOffset, qreal __yOffset)
{
    if(m_xOffset == __xOffset && m_yOffset ==__yOffset )
        return false;
    m_xOffset = __xOffset,
    m_yOffset =__yOffset;
    updateTransform();
    return true;
}

bool Plot2DBaseTransformNode::setLimitsX( qreal __max, qreal __min )
{
    if( m_xMax == __max &&  m_xMin == __min)
        return false;
    m_xMax = __max;
    m_xMin = __min;
    updateTransform();
    return true;
}
bool Plot2DBaseTransformNode::setLimitsY( qreal __max, qreal __min )
{
    if(m_yMax == __max && m_yMin == __min)
        return false;
    m_yMax = __max;
    m_yMin = __min;
    updateTransform();
    return true;
}

void Plot2DBaseTransformNode::updateTransform()
{
    QMatrix4x4 matrix;

    m_xScaling = m_width/ (m_xMax - m_xMin);
    m_yScaling = m_height /(m_yMax - m_yMin);

    m_xOffset = -1.f*m_xMin * m_xScaling;
    m_yOffset = m_yMax * m_yScaling;
    matrix.translate(m_xOffset,
                     m_yOffset);
    matrix.scale(m_xScaling,
                 -1.f*m_yScaling); // flip y axis!
    setMatrix(matrix);
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
XYPlotter::XYPlotter(uint __maxTracks):
    Plot2DBaseTransformNode()
{
    if (__maxTracks <= 0)
        __maxTracks = 1;
    m_maxTraks = __maxTracks;
    m_pGeomNode = new PlotNode2D*[m_maxTraks];
    for(uint i = 0; i < m_maxTraks; i++)
    {
        m_pGeomNode[i] = new PlotNode2D;
        appendChildNode( m_pGeomNode[i] );
    }
}

XYPlotter::~XYPlotter()
{
    for(uint i = 0; i < m_maxTraks; i++)
    {
        delete m_pGeomNode[i];
    }
     delete m_pGeomNode;
}

bool XYPlotter::setChannelColor(uint __track, const QColor & __color )
{
    if(__track >= m_maxTraks)
        return false;
    return m_pGeomNode[__track]->setColor(__color);
}

void XYPlotter::setChannelData( uint __track, float * __pxData, float * __pyData, int __count )
{
    if(__track >= m_maxTraks)
        return;
    m_pGeomNode[__track]->setData(__pxData, __pyData, __count);
}

bool XYPlotter::setChannelLineWidth(uint __track, float __width)
{
    if(__track >= m_maxTraks)
        return false;
    return m_pGeomNode[__track]->setLineWidth(__width);
}

bool XYPlotter::stippleEnable(uint __track, bool __en, uint __factor)
{
    if(__track >= m_maxTraks)
        return false;
    return m_pGeomNode[__track]->stippleEnable(__en, __factor);
}

void XYPlotter::updateTransform()
{
    Plot2DBaseTransformNode::updateTransform();
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
XAxesNotchesGrid::XAxesNotchesGrid():
    Plot2DBaseTransformNode(),
    m_numNotches(4)
{
    m_pGeomNodeX = new PlotGrid2DGeometry();
    appendChildNode( m_pGeomNodeX );
}

XAxesNotchesGrid::~XAxesNotchesGrid()
{
    delete m_pGeomNodeX;
}

bool XAxesNotchesGrid::setSize( qreal __width, qreal __height )
{
    if(Plot2DBaseTransformNode::setSize(__width, __height))
    {
        updateData();
        return true;
    }
    return false;
}

bool XAxesNotchesGrid::setLimitsX( qreal __max, qreal __min )
{
    if(Plot2DBaseTransformNode::setLimitsX(__max, __min))
    {
        updateData();
        return true;
    }
    return false;
}

bool XAxesNotchesGrid::setColor( const QColor &__color )
{
    return (m_pGeomNodeX->setColor(__color));
}

bool XAxesNotchesGrid::setLineWidth(float __width)
{
    return (m_pGeomNodeX->setLineWidth(__width));
}

bool XAxesNotchesGrid::stippleEnable(bool __en, uint __factor)
{
    return (m_pGeomNodeX->stippleEnable(__en, __factor));
}

bool XAxesNotchesGrid::setGridNumNotches(int __num)
{
    if(__num < 0)
        __num = 0;
    if(__num > MAX_GRID_LINES)
        __num = MAX_GRID_LINES;
    if(__num == m_numNotches)
        return false;
    m_numNotches = __num;
    updateTransform();
    updateData();
    return true;
}

void XAxesNotchesGrid::updateData()
{
    float pDataXx[MAX_GRID_LINES*2];
    float pDataXy[MAX_GRID_LINES*2];
    float dist;
    float val;
    int k;
    float pix;
    if((m_numNotches-1) > 0)
    {
        dist = (m_xMax - m_xMin) / (m_numNotches-1);
        k = 0;
        for (int i = 0; i< m_numNotches; i++)
        {
            val = dist*i + m_xMin;
            pDataXx[k] = val;
            pDataXy[k] = m_yMin;
            k++;
            pDataXx[k] = val;
            pDataXy[k] = m_yMax;
            k++;
        }
        //-- Adjust fist and last lines --
        pix = m_pGeomNodeX->lineWidth()-1.f == 0.f ? 1.f : m_pGeomNodeX->lineWidth()/2;
        pDataXx[0] += (pix)/m_xScaling; //add pixels
        pDataXx[1] += (pix)/m_xScaling; //add pixels
        pDataXx[m_numNotches*2-1] -= (m_pGeomNodeX->lineWidth()/2.f)/m_xScaling; //add pixels
        pDataXx[m_numNotches*2-2] -= (m_pGeomNodeX->lineWidth()/2.f)/m_xScaling; //add pixels
        m_pGeomNodeX->setData(pDataXx, pDataXy, m_numNotches*2);
    }
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
XAxesNotchesSubGrid::XAxesNotchesSubGrid():
    XAxesNotchesGrid(),
    m_numSubNotches(1)
{
}

bool XAxesNotchesSubGrid::setSubGridNumNotches(int __num)
{
    if(__num < 0)
        __num = 0;
    if(__num > MAX_GRID_LINES)
        __num = MAX_GRID_LINES;
    if(__num == m_numSubNotches)
        return false;
    m_numSubNotches = __num;
    updateTransform();
    updateData();
    return true;
}

void XAxesNotchesSubGrid::updateData()
{
    float pDataXx[MAX_GRID_LINES*2];
    float pDataXy[MAX_GRID_LINES*2];
    float dist;
    float distSub;
    float val;
    float valSub;
    int k;

    if((m_numNotches-1) > 0 && m_numSubNotches > 0)
    {
        dist = (m_xMax - m_xMin) / (m_numNotches-1);
        k = 0;
        distSub = dist / (m_numSubNotches +1);
        for (int i = 0; i< m_numNotches-1; i++)
        {

            val = dist*i + m_xMin;
            for(int j = 0; j < m_numSubNotches; j++)
            {
                valSub = val + distSub*(j+1);
                pDataXx[k] = valSub;
                pDataXy[k] = m_yMin;
                k++;
                pDataXx[k] = valSub;
                pDataXy[k] = m_yMax;
                k++;
            }
        }
        m_pGeomNodeX->setData(pDataXx, pDataXy, m_numSubNotches*(m_numNotches-1)*2);
    }
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
XYGridPlotter::XYGridPlotter():
    Plot2DBaseTransformNode(),
    m_numXlines(4),
    m_numYlines(3)
{
    m_pGeomNodeX = new PlotGrid2DGeometry();
    appendChildNode( m_pGeomNodeX );
    m_pGeomNodeY = new PlotGrid2DGeometry();
    appendChildNode( m_pGeomNodeY );
}

XYGridPlotter::~XYGridPlotter()
{
    delete m_pGeomNodeX;
    delete m_pGeomNodeY;
}

bool XYGridPlotter::setSize( qreal __width, qreal __height )
{
    if(Plot2DBaseTransformNode::setSize(__width, __height))
    {
        updateData();
        return true;
    }
    return false;
}

bool XYGridPlotter::setLimitsX( qreal __max, qreal __min )
{
    if(Plot2DBaseTransformNode::setLimitsX(__max, __min))
    {
        updateData();
        return true;
    }
    return false;
}

bool XYGridPlotter::setLimitsY( qreal __max, qreal __min )
{
    if(Plot2DBaseTransformNode::setLimitsY(__max, __min))
    {
        updateData();
        return true;
    }
    return false;
}

bool XYGridPlotter::setColor( const QColor &__color )
{
    return (m_pGeomNodeX->setColor(__color) ||m_pGeomNodeY->setColor(__color));
}

bool XYGridPlotter::setLineWidth(float __width)
{
    return (m_pGeomNodeX->setLineWidth(__width) ||m_pGeomNodeY->setLineWidth(__width));
}

bool XYGridPlotter::stippleEnable(bool __en, uint __factor)
{
    return (m_pGeomNodeX->stippleEnable(__en, __factor) ||m_pGeomNodeY->stippleEnable(__en, __factor));
}

bool XYGridPlotter::setGridNumXlines(int __num)
{
    if(__num < 0)
        __num = 0;
    if(__num > MAX_GRID_LINES)
        __num = MAX_GRID_LINES;
    if(__num == m_numXlines)
        return false;
    m_numXlines = __num;
    updateTransform();
    updateData();
    return true;
}

bool XYGridPlotter::setGridNumYlines(int __num)
{
    if(__num < 0)
        __num = 0;
    if(__num > MAX_GRID_LINES)
        __num = MAX_GRID_LINES;
    if(__num == m_numYlines)
        return false;
    m_numYlines = __num;
    updateTransform();
    updateData();
    return true;
}

void XYGridPlotter::updateData()
{
    float pDataXx[MAX_GRID_LINES*2];
    float pDataXy[MAX_GRID_LINES*2];
    float pDataYx[MAX_GRID_LINES*2];
    float pDataYy[MAX_GRID_LINES*2];
    float dist;
    float val;
    int k;
    float pix;
    if((m_numXlines-1) > 0)
    {
        dist = (m_xMax - m_xMin) / (m_numXlines-1);
        k = 0;
        for (int i = 0; i< m_numXlines; i++)
        {
            val = dist*i + m_xMin;
            pDataXx[k] = val;
            pDataXy[k] = m_yMin;
            k++;
            pDataXx[k] = val;
            pDataXy[k] = m_yMax;
            k++;
        }
        //-- Adjust fist and last lines --
        pix = m_pGeomNodeX->lineWidth()-1.f == 0.f ? 1.f : m_pGeomNodeX->lineWidth()/2;
        pDataXx[0] += (pix)/m_xScaling; //add pixels
        pDataXx[1] += (pix)/m_xScaling; //add pixels
        pDataXx[m_numXlines*2-1] -= (m_pGeomNodeX->lineWidth()/2.f)/m_xScaling; //add pixels
        pDataXx[m_numXlines*2-2] -= (m_pGeomNodeX->lineWidth()/2.f)/m_xScaling; //add pixels
        m_pGeomNodeX->setData(pDataXx, pDataXy, m_numXlines*2);
    }

    if((m_numYlines-1) > 0)
    {
        dist = (m_yMax - m_yMin) / (m_numYlines-1);
        k = 0;
        for (int i = 0; i< m_numYlines; i++)
        {
            val = dist*i + m_yMin;
            pDataYx[k] = m_xMin;
            pDataYy[k] = val;
            k++;
            pDataYx[k] = m_xMax;
            pDataYy[k] = val;
            k++;
        }
        //-- Adjust fist and last lines --
        pix = m_pGeomNodeY->lineWidth()-1.f == 0.f ? 1.f : m_pGeomNodeY->lineWidth()/2;
        pDataYy[0] += (pix)/m_yScaling; //add a pixel
        pDataYy[1] += (pix)/m_yScaling; //add a pixel
        pDataYy[m_numYlines*2-1] -= (m_pGeomNodeY->lineWidth()/2.f)/m_yScaling; //add pixels
        pDataYy[m_numYlines*2-2] -= (m_pGeomNodeY->lineWidth()/2.f)/m_yScaling; //add pixels
        m_pGeomNodeY->setData(pDataYx, pDataYy, m_numYlines*2);
    }
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
XYSubGridPlotter::XYSubGridPlotter():
    XYGridPlotter(),
    m_numXsubLines(1),
    m_numYsubLines(2)
{
}

bool XYSubGridPlotter::setSubGridNumXlines(int __num)
{
    if(__num < 0)
        __num = 0;
    if(__num > MAX_GRID_LINES)
        __num = MAX_GRID_LINES;
    if(__num == m_numXsubLines)
        return false;
    m_numXsubLines = __num;
    updateTransform();
    updateData();
    return true;
}

bool XYSubGridPlotter::setSubGridNumYlines(int __num)
{
    if(__num < 0)
        __num = 0;
    if(__num > MAX_GRID_LINES)
        __num = MAX_GRID_LINES;
    if(__num == m_numYsubLines)
        return false;
    m_numYsubLines = __num;
    updateTransform();
    updateData();
    return true;
}

void XYSubGridPlotter::updateData()
{
    float pDataXx[MAX_GRID_LINES*2];
    float pDataXy[MAX_GRID_LINES*2];
    float pDataYx[MAX_GRID_LINES*2];
    float pDataYy[MAX_GRID_LINES*2];
    float dist;
    float distSub;
    float val;
    float valSub;
    int k;

    if((m_numXlines-1) > 0 && m_numXsubLines > 0)
    {
        dist = (m_xMax - m_xMin) / (m_numXlines-1);
        k = 0;
        distSub = dist / (m_numXsubLines +1);
        for (int i = 0; i< m_numXlines-1; i++)
        {

            val = dist*i + m_xMin;
            for(int j = 0; j < m_numXsubLines; j++)
            {
                valSub = val + distSub*(j+1);
                pDataXx[k] = valSub;
                pDataXy[k] = m_yMin;
                k++;
                pDataXx[k] = valSub;
                pDataXy[k] = m_yMax;
                k++;
            }
        }
        m_pGeomNodeX->setData(pDataXx, pDataXy, m_numXsubLines*(m_numXlines-1)*2);
    }

    if((m_numYlines-1) > 0 && m_numYsubLines > 0)
    {
        dist = (m_yMax - m_yMin) / (m_numYlines-1);
        k = 0;
        distSub = dist / (m_numYsubLines +1);
        for (int i = 0; i< m_numYlines-1; i++)
        {

            val = dist*i + m_yMin;
            for(int j = 0; j < m_numYsubLines; j++)
            {
                valSub = val + distSub*(j+1);
                pDataYx[k] = m_xMin;
                pDataYy[k] = valSub;
                k++;
                pDataYx[k] = m_xMax;
                pDataYy[k] = valSub;
                k++;
            }
        }
        m_pGeomNodeY->setData(pDataYx, pDataYy, m_numYsubLines*(m_numYlines-1)*2);
    }
}

