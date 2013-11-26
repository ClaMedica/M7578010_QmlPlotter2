#ifndef PLOTTRANSFORMS_H
#define PLOTTRANSFORMS_H

#include <QSGGeometryNode>
#include "PlotGeometries.h"

#define MAX_GRID_LINES  50

class Plot2DBaseTransformNode : public QSGTransformNode
{
public:
    Plot2DBaseTransformNode();
    ~Plot2DBaseTransformNode(){}

    virtual bool setSize( qreal __width, qreal __height );
    qreal width(){return m_width;}
    qreal height(){return m_height;}
    virtual bool setLimitsX( qreal __max, qreal __min );
    qreal xMax(){return m_xMax;}
    qreal xMin(){return m_xMin;}
    virtual bool setLimitsY( qreal __max, qreal __min );
    qreal yMax(){return m_yMax;}
    qreal yMin(){return m_yMin;}
    virtual bool setScaling( qreal __xScaling, qreal __yScaling );
    qreal xScaling(){return m_xScaling;}
    qreal yScaling(){return m_yScaling;}
    virtual bool setOffset(qreal __xOffset, qreal __yOffset);
    qreal xOffset(){return m_xOffset;}
    qreal yOffset(){return m_yOffset;}
    virtual bool stippleEnable(bool , uint){return false;}
    virtual bool setColor( const QColor & ){return false;}
    virtual bool setLineWidth(float){return false;}
    virtual void setData( float *, float *, int ){}
    virtual bool setChannelData( int, float *, float *){return false;}
    virtual bool setChannelColor( int , const QColor &){return false;}
    virtual bool setChannelLineWidth(int , float){return false;}

protected:
    virtual void updateTransform();

    qreal m_width;
    qreal m_height;
    qreal m_xScaling;
    qreal m_yScaling;
    qreal m_xOffset;
    qreal m_yOffset;
    qreal m_xMax;
    qreal m_xMin;
    qreal m_yMax;
    qreal m_yMin;
};

/**
 * @brief The MultiTrackPlotter class
 */
class MultiTrackPlotter : public Plot2DBaseTransformNode
{
public:
    MultiTrackPlotter();
    ~MultiTrackPlotter(){}
    bool setOverlay( bool __overlay );
    bool setDataFormat( int __channels, int __frames );
    bool setChannelData( int __channel, float *__pData, float  *__pData2 = NULL);
    bool setColor( const QColor &__color );
    bool setChannelColor( int __channel, const QColor &__color );
    bool setScaling( qreal __scaling, qreal __scaling2 = 1 );
    bool setLineWidth(float __width);
    bool setChannelLineWidth(int __channel, float __width);

protected:
    void updateTransform();

private:
    int m_frame_count;
    int m_channel_count;
    bool m_overlay;
    qreal m_scaling;
};

/**
 * @brief The XYPlotter class
 */
class XYPlotter : public Plot2DBaseTransformNode
{
public:
    XYPlotter();
    ~XYPlotter();
    bool setColor( const QColor &__color );
    void setData( float * __pxData, float * __pyData, int __count );
    bool setLineWidth(float __width);
    bool stippleEnable(bool __en, uint __factor = 3);

protected:
    void updateTransform();

private:
    PlotNode2D *m_pGeomNode;
};

/**
 * @brief The XYGridPlotter class
 */
class XYGridPlotter : public Plot2DBaseTransformNode
{
public:
    XYGridPlotter();
    ~XYGridPlotter();
    bool setSize( qreal __width, qreal __height );
    bool setLimitsX( qreal __max, qreal __min );
    bool setLimitsY( qreal __max, qreal __min );
    bool setColor( const QColor &__color );
    bool setLineWidth(float __width);
    bool stippleEnable(bool __en, uint __factor = 3);
    bool setGridNumXlines(int __num);
    bool setGridNumYlines(int __num);

protected:
    virtual void updateData();

   PlotGrid2DGeometry *m_pGeomNodeX;
   PlotGrid2DGeometry *m_pGeomNodeY;

   int m_numXlines;
   int m_numYlines;
};

class XYSubGridPlotter : public XYGridPlotter
{
public:
    XYSubGridPlotter();
    ~XYSubGridPlotter(){}

    bool setSubGridNumXlines(int __num);
    bool setSubGridNumYlines(int __num);

protected:
    void updateData();

   int m_numXsubLines;
   int m_numYsubLines;
};



#endif // PLOTTRANSFORMS_H







