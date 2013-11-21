#ifndef Plot2D_H
#define Plot2D_H

#include <QQuickItem>
#include <QTimer>
#include "PlotGeometries.h"
#include "PlotTransforms.h"
/**
 * @brief The Plot2D class
 */
class Plot2D : public QQuickItem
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

    Plot2D( QQuickItem * __pParent = 0 );
    ~Plot2D();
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
    void initScopeReader( /*Plot2DShm *,*/ int __index );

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

/**
 * @brief The PlotGrid2D class
 */
class PlotGrid2D : public QQuickItem
{
    Q_OBJECT
    Q_PROPERTY(int numXlines READ numXlines WRITE setNumXlines)
    Q_PROPERTY(int numYlines READ numYlines WRITE setNumYlines)
    Q_PROPERTY(qreal xMax READ xMax WRITE setXmax)
    Q_PROPERTY(qreal xMin READ xMin WRITE setXmin)
    Q_PROPERTY(qreal yMax READ yMax WRITE setYmax)
    Q_PROPERTY(qreal yMin READ yMin WRITE setYmin)
    Q_PROPERTY(qreal lineWidth READ lineWidth WRITE setLineWidth)
    Q_PROPERTY(QColor lineColor READ lineColor WRITE setLineColor)
    Q_PROPERTY(bool stippleEn READ stippleEn WRITE setStippleEn)
    Q_PROPERTY(uint stippleFactor READ stippleFactor WRITE setStippleFactor)

public:
    PlotGrid2D( QQuickItem * __pParent = 0 );
    ~PlotGrid2D();

    int numXlines(){return m_numXlines;}
    int numYlines(){return m_numYlines;}
    qreal xMax(){return m_xMax;}
    qreal yMax(){return m_yMax;}
    qreal xMin(){return m_xMin;}
    qreal yMin(){return m_yMin;}
    qreal lineWidth(){return m_lineWidth;}
    QColor lineColor(){return m_lineColor;}
    bool stippleEn(){return m_stippleEn;}
    uint stippleFactor(){return m_stippleFactor;}

public slots:
    void setNumXlines(int __numLines);
    void setNumYlines(int __numLines);
    void setXmax(qreal __max);
    void setXmin(qreal __min);
    void setYmax(qreal __max);
    void setYmin(qreal __min);
    void setLineWidth(qreal __lWidth);
    void setLineColor(QColor __color);
    void setStippleEn(bool __en);
    void setStippleFactor(uint __factor);

protected:
    QSGNode * updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData * __updatePaintNodeData);

    bool m_dirty_top_node;
    bool m_dirty_colors;

    qreal m_xMax;
    qreal m_xMin;
    qreal m_yMax;
    qreal m_yMin;
    int m_numXlines;
    int m_numYlines;

    QColor m_lineColor;
    float m_lineWidth;
    uint m_stippleFactor;
    bool m_stippleEn;
};

class PlotSubGrid2D : public PlotGrid2D
{
    Q_OBJECT
    Q_PROPERTY(int numXsubLines READ numXsubLines WRITE setNumXsubLines)
    Q_PROPERTY(int numYsubLines READ numYsubLines WRITE setNumYsubLines)

public:
    PlotSubGrid2D( QQuickItem * __pParent = 0 );
    ~PlotSubGrid2D();

    int numXsubLines(){return m_numXsubLines;}
    int numYsubLines(){return m_numYsubLines;}

public slots:
    void setNumXsubLines(int __numLines);
    void setNumYsubLines(int __numLines);

protected:
    QSGNode * updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData * __updatePaintNodeData);

    int m_numXsubLines;
    int m_numYsubLines;
};

#endif // Plot2D_H
