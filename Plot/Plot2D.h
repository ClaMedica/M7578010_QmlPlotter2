#ifndef Plot2D_H
#define Plot2D_H

#include <QQuickItem>
#include <QTimer>
#include "PlotGeometries.h"
#include "PlotTransforms.h"
#include "Plot2DTCPClient.h"

#define DEFAULT_MAX_TRACKS  4
/**
 * @brief The Plot2D class
 */
class Plot2DAbstarct : public QQuickItem
{
    Q_OBJECT

    Q_PROPERTY( float xMax READ xMax WRITE setXMax NOTIFY limitsChanged)
    Q_PROPERTY( float xMin READ xMin WRITE setXMin NOTIFY limitsChanged)
    Q_PROPERTY( float yMax READ yMax WRITE setYMax NOTIFY limitsChanged)
    Q_PROPERTY( float yMin READ yMin WRITE setYMin NOTIFY limitsChanged)
    Q_PROPERTY( QVariantList trackColors READ trackColors WRITE setTrackColors NOTIFY appearanceChanged)
    Q_PROPERTY( float lineWidth READ lineWidth WRITE setLineWidth  NOTIFY appearanceChanged)
    Q_PROPERTY( float maxTracks READ maxTracks)

public:
    Plot2DAbstarct( uint __maxTracks  = DEFAULT_MAX_TRACKS, QQuickItem * __pParent = 0 );
    ~Plot2DAbstarct();

    float xMax() const { return m_xMax; }
    void setXMax( float __f );

    float yMax() const { return m_yMax; }
    void setYMax( float __f );

    float xMin() const { return m_xMin; }
    void setXMin( float __f );

    float yMin() const { return m_yMin; }
    void setYMin( float __f );

    QVariantList trackColors() const { return m_colors; }
    void setTrackColors( const QVariantList & __colors );

    float lineWidth(){return m_lineWidth;}
    void setLineWidth(float __width);

    uint maxTracks(){return m_maxTracks;}

    Q_INVOKABLE void enableTrack(uint __track, bool __en){if (__track >= m_maxTracks) return;  m_pEnTrack[__track] = __en;}
    Q_INVOKABLE bool isTrackEnabled(uint __track){if (__track >= m_maxTracks) return false; return m_pEnTrack[__track];}

signals:
    void appearanceChanged();
    void limitsChanged();

protected:
    virtual QSGNode * updatePaintNode(QSGNode * , UpdatePaintNodeData *){return NULL;}
    virtual void geometryChanged(const QRectF & __newGeometry, const QRectF & __oldGeometry);

    uint m_maxTracks;
    float **m_pxData;
    float **m_pyData;
    int *m_pDataLenght;
    bool *m_pEnTrack;

    qreal m_xMax;
    qreal m_xMin;
    qreal m_yMax;
    qreal m_yMin;
    QVariantList m_colors;
    float m_lineWidth;
    Plot2DBaseTransformNode m_transform;
    bool m_dirty_top_node;
    bool m_dirty_colors;

};


/**
 * @brief The Plot2DRealTime class
 */
class Plot2DRealTime : public Plot2DAbstarct
{
    Q_OBJECT
    Q_PROPERTY( int serverPort READ serverPort WRITE setServerPort NOTIFY serverChanged)
    Q_PROPERTY( QString serverAddress READ serverAddress WRITE setServerAddress NOTIFY serverChanged)
    Q_PROPERTY(float samplingFrq READ samplingFrq WRITE setSamplingFrq NOTIFY samplingFrqChanged)
    Q_PROPERTY( int updateInterval READ updateInterval WRITE setUpdateInterval  NOTIFY updateIntervalChanged)
    Q_PROPERTY( bool running READ running WRITE setRunning NOTIFY runningChanged )
    Q_PROPERTY(qreal time READ time NOTIFY timeChanged())
    Q_PROPERTY( float pageTime READ pageTime WRITE setPageTime NOTIFY pageTimeChanged)

public:
    Plot2DRealTime(uint __maxTracks  = DEFAULT_MAX_TRACKS, QQuickItem * __pParent = 0 );
    ~Plot2DRealTime();

    int serverPort() const { return m_pTcpClient->hostPort(); }
    void setServerPort( int );

    void setServerAddress( QString __address );
    QString serverAddress() const { return m_pTcpClient->hostAddress().toString(); }

    float samplingFrq();
    void setSamplingFrq(float __frq);

    int updateInterval() const;
    void setUpdateInterval( int __i );

    bool running() const { return m_running; }
    void setRunning( bool __running );

    float pageTime(){return m_pageTime;}
    void setPageTime(float __pageTime);

    float time(){return m_pTcpClient->time();}

    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();

signals:
    void serverChanged();
    void runningChanged( bool __running );
    void samplingFrqChanged();
    void pageTimeChanged();
    void timeChanged();
    void updateIntervalChanged();

protected Q_SLOTS:
    void pullData();

protected:
    virtual QSGNode * updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData * __updatePaintNodeData);

    Plot2DTCPClient *m_pTcpClient;

    bool m_running;
    QTimer *m_pTimer;
    qreal m_pageTime;
};


/**
 * @brief The Plot2DStationary class
 */
class Plot2DStationary : public Plot2DAbstarct
{
    Q_OBJECT

public:
    Plot2DStationary(uint __maxTracks  = DEFAULT_MAX_TRACKS, QQuickItem * __pParent = 0 );
    ~Plot2DStationary();

public Q_SLOTS:
    void draw( uint __track, float *__pxData, float *__pyData, uint __dataLenght);

};

/**
 * @brief The PlotGrid2D class
 */
class PlotGrid2D : public QQuickItem
{
    Q_OBJECT
    Q_PROPERTY(int numXlines READ numXlines WRITE setNumXlines NOTIFY appearanceChanged)
    Q_PROPERTY(int numYlines READ numYlines WRITE setNumYlines NOTIFY appearanceChanged)
    Q_PROPERTY(qreal xMax READ xMax WRITE setXmax NOTIFY limitsChanged)
    Q_PROPERTY(qreal xMin READ xMin WRITE setXmin NOTIFY limitsChanged)
    Q_PROPERTY(qreal yMax READ yMax WRITE setYmax NOTIFY limitsChanged)
    Q_PROPERTY(qreal yMin READ yMin WRITE setYmin NOTIFY limitsChanged)
    Q_PROPERTY(qreal lineWidth READ lineWidth WRITE setLineWidth NOTIFY appearanceChanged)
    Q_PROPERTY(QColor lineColor READ lineColor WRITE setLineColor NOTIFY appearanceChanged)
    Q_PROPERTY(bool stippleEn READ stippleEn WRITE setStippleEn NOTIFY appearanceChanged)
    Q_PROPERTY(uint stippleFactor READ stippleFactor WRITE setStippleFactor NOTIFY appearanceChanged)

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

signals:
    void appearanceChanged();
    void limitsChanged();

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
    Q_PROPERTY(int numXsubLines READ numXsubLines WRITE setNumXsubLines NOTIFY appearanceChanged)
    Q_PROPERTY(int numYsubLines READ numYsubLines WRITE setNumYsubLines NOTIFY appearanceChanged)

public:
    PlotSubGrid2D( QQuickItem * __pParent = 0 );
    ~PlotSubGrid2D();

    int numXsubLines(){return m_numXsubLines;}
    int numYsubLines(){return m_numYsubLines;}

public slots:
    void setNumXsubLines(int __numLines);
    void setNumYsubLines(int __numLines);

signals:
    void appearanceChanged();

protected:
    QSGNode * updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData * __updatePaintNodeData);

    int m_numXsubLines;
    int m_numYsubLines;
};

#endif // Plot2D_H
