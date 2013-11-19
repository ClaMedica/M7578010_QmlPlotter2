#ifndef OSCILLOSCOPE_H
#define OSCILLOSCOPE_H
/************************************************************************
*
* Copyright 2010-2011 Jakob Leben (jakob.leben@gmail.com)
*
* This file is part of Qt GUI for SuperCollider.
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
*
* You should have received a copy of the GNU General Public License
* along with this program.  If not, see <http://www.gnu.org/licenses/>.
*
************************************************************************/

#include <QQuickItem>
#include <QSGGeometryNode>
#include <QSGGeometry>
#include <QSGFlatColorMaterial>
#include <QTimer>


// FIXME: Due to Qt bug #22829, moc can not process headers that include
// boost/type_traits/detail/has_binary_operator.hp from boost 1.48, so
// we have to wrap the shm interface into a separate class.

class OscilloscopeShm;
class PlotNode2D;

class Oscilloscope : public QQuickItem
{
    Q_OBJECT
    Q_ENUMS( Mode_t )
    Q_PROPERTY( int server READ serverPort WRITE setServerPort )
    Q_PROPERTY( int buffer READ bufferNumber WRITE setBufferNumber )
    Q_PROPERTY( float xOffset READ xOffset WRITE setXOffset )
    Q_PROPERTY( float yOffset READ yOffset WRITE setYOffset )
    Q_PROPERTY( float xZoom READ xZoom WRITE setXZoom )
    Q_PROPERTY( float yZoom READ yZoom WRITE setYZoom )
    Q_PROPERTY( Mode_t mode READ mode WRITE setMode )
    Q_PROPERTY( QVariantList trackColors READ trackColors WRITE setTrackColors )
    Q_PROPERTY( float lineWidth READ lineWidth WRITE setLineWidth )
    Q_PROPERTY( int updateInterval READ updateInterval WRITE setUpdateInterval )
    Q_PROPERTY( bool running READ running WRITE setRunning NOTIFY runningChanged )

public:
    enum Mode_t {
        TrackMode,
        OverlayMode,
        XYMode
    };

    Oscilloscope( QQuickItem * __pParent = 0 );
    ~Oscilloscope();
    int serverPort() const { return m_srvPort; }
    void setServerPort( int );

    void setBufferNumber( int );
    int bufferNumber() const { return m_scopeIndex; }

    float xOffset() const { return m_xOffset; }
    void setXOffset( float __f ) { m_xOffset = __f; }

    float yOffset() const { return m_yOffset; }
    void setYOffset( float __f ) { m_yOffset = __f; }

    float xZoom() const { return m_xZoom; }
    void setXZoom( float __f ) { m_xZoom = __f; }

    float yZoom() const { return m_yZoom; }
    void setYZoom( float __f ) { m_yZoom = __f; }

    Mode_t mode() const { return m_mode; }
    void setMode( Mode_t mode ) { m_mode = mode; m_dirty_top_node = true; }

    QVariantList trackColors() const { return m_colors; }
    void setTrackColors( const QVariantList & __colors )
    {
        m_colors =__colors;
        m_dirty_colors = true;
        update();
    }

    float lineWidth(){return m_lineWidth;}
    void setLineWidth(float __width)
    {
        if(__width <= 0.0)
            __width = 1.0;
        if(__width != m_lineWidth)
        {
            m_lineWidth = __width;
            update();
        }
    }

    int updateInterval() const;
    void setUpdateInterval( int __i );

    bool running() const { return m_running; }
    void setRunning( bool __running )
    {
        if (__running)
            start();
        else
            stop();
    }

    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();

signals:
    void runningChanged( bool __running );

protected:
    QSGNode * updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData * __updatePaintNodeData);

private Q_SLOTS:
    void pullData();

private:
    void connectSharedMemory( int __port );
    void initScopeReader( OscilloscopeShm *, int __index );

    int m_srvPort;
    int m_scopeIndex;

    bool m_running;
    float *m_pData;
    uint m_availableFrames;

    QTimer *m_pTimer;
    float m_xOffset;
    float m_yOffset;
    float m_xZoom;
    float m_yZoom;
    Mode_t m_mode;
    QVariantList m_colors;

    bool m_dirty_top_node;
    bool m_dirty_colors;

    float m_lineWidth;
};

class MultiTrackPlotter : public QSGNode
{
public:
    MultiTrackPlotter();
    void setOverlay( bool __overlay );
    void setDataFormat( int __channels, int __frames );
    void setChannelData( int __channel, float *__pData );
    void setColor( const QColor &__color );
    void setChannelColor( int __channel, const QColor &__color );
    void setSize( qreal __width, qreal __height );
    void setScaling( qreal __scaling );
    void setLineWidth(float __width);
    void setChannelLineWidth(int __channel, float __width);

private:
    void updateTransform();

    int m_frame_count;
    int m_channel_count;
    bool m_overlay;
    qreal m_scaling;
    qreal m_width;
    qreal m_height;
};

class XYPlotter : public QSGTransformNode
{
public:
    XYPlotter();

    void setSize( qreal __width, qreal __height );
    void setScaling( qreal __xScaling, qreal __yScaling );
    void setColor( const QColor &__color );
    void setData( float * __pxData, float * __pyData, int __count );
    void setLineWidth(float __width);

private:
    void updateTransform();

    PlotNode2D *m_geom_node;
    qreal m_width;
    qreal m_height;
    qreal m_xScaling;
    qreal m_yScaling;
};

class PlotNode1D : public QSGGeometryNode
{
public:
    PlotNode1D();
    void setData( float *__data, int __count );
    void setColor( const QColor &__color );
    void setLineWidth(float __width);

private:
    QSGGeometry m_geometry;
    QSGFlatColorMaterial m_material;
    float m_lineWidth;
};

class PlotNode2D: public QSGGeometryNode
{
public:
    PlotNode2D();
    void setData( float * __xData, float * __yData, int __count );
    void setColor( const QColor & __color );
    void setLineWidth(float __width);

private:
    QSGGeometry m_geometry;
    QSGFlatColorMaterial m_material;
    float m_lineWidth;
};


#endif // OSCILLOSCOPE_H
