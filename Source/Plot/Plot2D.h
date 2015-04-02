#ifndef Plot2D_H
#define Plot2D_H

#include <QQuickItem>
#include <QTimer>
#include "PlotGeometries.h"
#include "PlotTransforms.h"
#include "Plot2DTCPClient.h"
#include "msignal.h"

#define DEFAULT_MAX_TRACKS  16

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

    Q_PROPERTY( float xAbsoluteMax READ xAbsoluteMax WRITE setXAbsoluteMax NOTIFY limitsChanged)
    Q_PROPERTY( float xAbsoluteMin READ xAbsoluteMin WRITE setXAbsoluteMin NOTIFY limitsChanged)
    Q_PROPERTY( float yAbsoluteMax READ yAbsoluteMax WRITE setYAbsoluteMax NOTIFY limitsChanged)
    Q_PROPERTY( float yAbsoluteMin READ yAbsoluteMin WRITE setYAbsoluteMin NOTIFY limitsChanged)

    Q_PROPERTY( QVariantList zoomR READ zoomR WRITE setZoomR NOTIFY limitsChanged)    
    Q_PROPERTY( QString plotName READ plotName WRITE setPlotName NOTIFY plotNameChanged)

    Q_PROPERTY( QVariantList trackColors READ trackColors WRITE setTrackColors NOTIFY appearanceChanged)
    Q_PROPERTY( QVariantList lineWidth READ lineWidth WRITE setLineWidth  NOTIFY appearanceChanged)
    Q_PROPERTY( float maxTracks READ maxTracks WRITE setMaxTracks NOTIFY maxTracksChanged)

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

    float xAbsoluteMax() const { return m_xAbsoluteMax; }
    void setXAbsoluteMax( float __f );

    float yAbsoluteMax() const { return m_yAbsoluteMax; }
    void setYAbsoluteMax( float __f );

    float xAbsoluteMin() const { return m_xAbsoluteMin; }
    void setXAbsoluteMin( float __f );

    float yAbsoluteMin() const { return m_yAbsoluteMin; }
    void setYAbsoluteMin( float __f );

    QVariantList zoomR(){return m_zoomR;}
    void setZoomR(QVariantList __zoomR);



    QString plotName(){return m_plotName;}
    void setPlotName(QString __name);

    QVariantList trackColors() const { return m_colors; }
    void setTrackColors( const QVariantList & __colors );

    QVariantList lineWidth(){return m_lineWidth;}
    void setLineWidth(QVariantList __width);

    uint maxTracks(){return m_maxTracks;}
    void setMaxTracks(uint __n);


    Q_INVOKABLE void enableTrack(uint __track, bool __en){if (__track >= m_maxTracks) return;  m_pEnTrack[__track] = __en;}
    Q_INVOKABLE bool isTrackEnabled(uint __track){if (__track >= m_maxTracks) return false; return m_pEnTrack[__track];}
    Q_INVOKABLE QVariantList trackInfo(QString __infoType,float __parameter=0,int __index=-1);
public slots:
    void setTrackColor(const QVariant &__color, uint __index);
signals:
    void appearanceChanged();
    void limitsChanged();
    void plotNameChanged();
    void maxTracksChanged();

protected:
    virtual QSGNode * updatePaintNode(QSGNode * , UpdatePaintNodeData *){return NULL;}
    virtual void geometryChanged(const QRectF & __newGeometry, const QRectF & __oldGeometry);
    void calculateMaxMin(float __xOriZ, float __yOriZ, float __wRectZ, float __hRectZ);

    uint m_maxTracks;
    float **m_pxData;
    float **m_pyData;
    int *m_pDataLenght;
    bool *m_pEnTrack;

    qreal m_xMax;
    qreal m_xMin;
    qreal m_yMax;
    qreal m_yMin;

    qreal m_xAbsoluteMax;
    qreal m_xAbsoluteMin;
    qreal m_yAbsoluteMax;
    qreal m_yAbsoluteMin;

    QVariantList m_zoomR;
    QString m_plotName;
    int m_debugIt;

    QVariantList m_colors;
    QVariantList m_defaultColors;

    QVariantList m_lineWidth;
    QStringList m_trackNames;
    Plot2DBaseTransformNode m_transform;
    bool m_dirty_top_node;
    bool m_dirty_colors;
    uchar m_numOfTracks;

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
    Q_PROPERTY(QString socketState READ socketState NOTIFY socketStateChanged)
    Q_PROPERTY(QVariantList lastSample READ lastSample NOTIFY lastSampleChanged)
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

    QString socketState(){return m_socketState;}
    QVariantList lastSample(){return m_lastSample;}

    Q_INVOKABLE qulonglong saveData(void);

    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();

signals:
    void serverChanged();
    void runningChanged( bool __running );
    void samplingFrqChanged();
    void pageTimeChanged();
    void timeChanged();
    void updateIntervalChanged();
    void socketStateChanged();
    void lastSampleChanged();
protected Q_SLOTS:
    void pullData();
    void setSocketState();
    void onDisconnectFromHost();
    void onTcpError(QAbstractSocket::SocketError);

protected:
    virtual QSGNode * updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData * __updatePaintNodeData);

    Plot2DTCPClient *m_pTcpClient;

    bool m_running;
    QTimer *m_pTimer;
    qreal m_pageTime;
    QString m_socketState;
    QVariantList m_lastSample;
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

public slots:
    void clearGraph();
    void drawTrack(QVariantList __track,int __index=-1);
    void updateData(uint __trackNum, float *__pDataX, float *__pDataY, int __dataLen, bool __update = true);

protected:
    virtual QSGNode * updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData * __updatePaintNodeData);

private:
};

/**
 * @brief The PlotGrid2D class
 */
class PlotGrid2D : public QQuickItem
{
    Q_OBJECT
    Q_PROPERTY(qreal xMax READ xMax WRITE setXmax NOTIFY limitsChanged)
    Q_PROPERTY(qreal xMin READ xMin WRITE setXmin NOTIFY limitsChanged)
    Q_PROPERTY(qreal yMax READ yMax WRITE setYmax NOTIFY limitsChanged)
    Q_PROPERTY(qreal yMin READ yMin WRITE setYmin NOTIFY limitsChanged)

    // MAIN GRID
    Q_PROPERTY(int numXlines READ numXlines WRITE setNumXlines NOTIFY appearanceChanged)
    Q_PROPERTY(int numYlines READ numYlines WRITE setNumYlines NOTIFY appearanceChanged)
    Q_PROPERTY(qreal lineWidth READ lineWidth WRITE setLineWidth NOTIFY appearanceChanged)
    Q_PROPERTY(QColor lineColor READ lineColor WRITE setLineColor NOTIFY appearanceChanged)
    Q_PROPERTY(bool stippleEn READ stippleEn WRITE setStippleEn NOTIFY appearanceChanged)
    Q_PROPERTY(uint stippleFactor READ stippleFactor WRITE setStippleFactor NOTIFY appearanceChanged)

    // SUB GRID
    Q_PROPERTY(int numXlinesSub READ numXlinesSub WRITE setNumXlinesSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(int numYlinesSub READ numYlinesSub WRITE setNumYlinesSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(qreal lineWidthSub READ lineWidthSub WRITE setLineWidthSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(QColor lineColorSub READ lineColorSub WRITE setLineColorSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(bool stippleEnSub READ stippleEnSub WRITE setStippleEnSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(uint stippleFactorSub READ stippleFactorSub WRITE setStippleFactorSub NOTIFY appearanceSubChanged)

public:
    PlotGrid2D( QQuickItem * __pParent = 0 );
    ~PlotGrid2D();

    qreal xMax(){return m_xMax;}
    qreal yMax(){return m_yMax;}
    qreal xMin(){return m_xMin;}
    qreal yMin(){return m_yMin;}

    int numXlines(){return m_numXlines;}
    int numYlines(){return m_numYlines;}
    qreal lineWidth(){return m_lineWidth;}
    QColor lineColor(){return m_lineColor;}
    bool stippleEn(){return m_stippleEn;}
    uint stippleFactor(){return m_stippleFactor;}

    int numXlinesSub(){return m_numXlinesSub;}
    int numYlinesSub(){return m_numYlinesSub;}
    qreal lineWidthSub(){return m_lineWidthSub;}
    QColor lineColorSub(){return m_lineColorSub;}
    bool stippleEnSub(){return m_stippleEnSub;}
    uint stippleFactorSub(){return m_stippleFactorSub;}

public slots:
    void setXmax(qreal __max);
    void setXmin(qreal __min);
    void setYmax(qreal __max);
    void setYmin(qreal __min);

    void setNumXlines(int __numLines);
    void setNumYlines(int __numLines);
    void setLineWidth(qreal __lWidth);
    void setLineColor(QColor __color);
    void setStippleEn(bool __en);
    void setStippleFactor(uint __factor);

    void setNumXlinesSub(int __numLines);
    void setNumYlinesSub(int __numLines);
    void setLineWidthSub(qreal __lWidth);
    void setLineColorSub(QColor __color);
    void setStippleEnSub(bool __en);
    void setStippleFactorSub(uint __factor);

signals:
    void appearanceChanged();
    void appearanceSubChanged();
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

    int m_numXlinesSub;
    int m_numYlinesSub;
    QColor m_lineColorSub;
    float m_lineWidthSub;
    uint m_stippleFactorSub;
    bool m_stippleEnSub;
};

#endif // Plot2D_H
