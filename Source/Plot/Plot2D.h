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

    Q_PROPERTY( double xMax READ xMax WRITE setXMax NOTIFY limitsChanged)
    Q_PROPERTY( double xMin READ xMin WRITE setXMin NOTIFY limitsChanged)
    Q_PROPERTY( double yMax READ yMax WRITE setYMax NOTIFY limitsChanged)
    Q_PROPERTY( double yMin READ yMin WRITE setYMin NOTIFY limitsChanged)

    Q_PROPERTY( double xAbsoluteMax READ xAbsoluteMax WRITE setXAbsoluteMax NOTIFY limitsChanged)
    Q_PROPERTY( double xAbsoluteMin READ xAbsoluteMin WRITE setXAbsoluteMin NOTIFY limitsChanged)
    Q_PROPERTY( double yAbsoluteMax READ yAbsoluteMax WRITE setYAbsoluteMax NOTIFY limitsChanged)
    Q_PROPERTY( double yAbsoluteMin READ yAbsoluteMin WRITE setYAbsoluteMin NOTIFY limitsChanged)

    Q_PROPERTY( QVariantList zoomR READ zoomR WRITE setZoomR NOTIFY limitsChanged)    
    Q_PROPERTY( QString plotName READ plotName WRITE setPlotName NOTIFY plotNameChanged)

    Q_PROPERTY( QVariantList trackColors READ trackColors WRITE setTrackColors NOTIFY appearanceChanged)
    Q_PROPERTY( QVariantList lineWidth READ lineWidth WRITE setLineWidth  NOTIFY appearanceChanged)
    Q_PROPERTY( double maxTracks READ maxTracks WRITE setMaxTracks NOTIFY maxTracksChanged)

public:
    Plot2DAbstarct( uint __maxTracks  = DEFAULT_MAX_TRACKS, QQuickItem * __pParent = 0 );
    ~Plot2DAbstarct();

    double xMax() const { return m_xMax; }
    void setXMax( double __f );

    double yMax() const { return m_yMax; }
    void setYMax( double __f );

    double xMin() const { return m_xMin; }
    void setXMin( double __f );

    double yMin() const { return m_yMin; }
    void setYMin( double __f );

    double xAbsoluteMax() const { return m_xAbsoluteMax; }
    void setXAbsoluteMax( double __f );

    double yAbsoluteMax() const { return m_yAbsoluteMax; }
    void setYAbsoluteMax( double __f );

    double xAbsoluteMin() const { return m_xAbsoluteMin; }
    void setXAbsoluteMin( double __f );

    double yAbsoluteMin() const { return m_yAbsoluteMin; }
    void setYAbsoluteMin( double __f );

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
    Q_INVOKABLE QVariantList trackInfo(QString __infoType,double __parameter=0,int __index=-1);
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
    void setTrackData(uint __index, double *__pxData, double *__pyData, int __dataLen, bool __ownX = false, bool __ownY = false);
    void calculateMaxMin(double __xOriZ, double __yOriZ, double __wRectZ, double __hRectZ);

    uint m_maxTracks;
    double **m_pxData;
    double **m_pyData;
    int *m_pDataLenght;
    bool *m_pEnTrack;
    bool *m_pOwnXData;
    bool *m_pOwnYData;

    double m_xMax;
    double m_xMin;
    double m_yMax;
    double m_yMin;

    double m_xAbsoluteMax;
    double m_xAbsoluteMin;
    double m_yAbsoluteMax;
    double m_yAbsoluteMin;

    QVariantList m_zoomR;
    QString m_plotName;
    int m_debugIt;

    QVariantList m_colors;
    QVariantList m_defaultColors;

    QVariantList m_lineWidth;
    QStringList m_trackNames;
    Plot2DBaseTransformNode m_transform;
    bool m_dirty_colors;
    bool m_dirty_top_node;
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
    Q_PROPERTY(double samplingFrq READ samplingFrq WRITE setSamplingFrq NOTIFY samplingFrqChanged)
    Q_PROPERTY( int updateInterval READ updateInterval WRITE setUpdateInterval  NOTIFY updateIntervalChanged)
    Q_PROPERTY( bool running READ running WRITE setRunning NOTIFY runningChanged )
    Q_PROPERTY(double time READ time NOTIFY timeChanged())
    Q_PROPERTY( double pageTime READ pageTime WRITE setPageTime NOTIFY pageTimeChanged)
    Q_PROPERTY(QString socketState READ socketState NOTIFY socketStateChanged)
    Q_PROPERTY(QVariantList lastSample READ lastSample NOTIFY lastSampleChanged)
public:
    Plot2DRealTime(uint __maxTracks  = DEFAULT_MAX_TRACKS, QQuickItem * __pParent = 0 );
    ~Plot2DRealTime();

    virtual void componentComplete();

    int serverPort() const { return m_pTcpClient->hostPort(); }
    void setServerPort( int );

    void setServerAddress( QString __address );
    QString serverAddress() const { return m_pTcpClient->hostAddress().toString(); }

    double samplingFrq();
    void setSamplingFrq(double __frq);

    int updateInterval() const;
    void setUpdateInterval( int __i );

    bool running() const { return m_running; }
    void setRunning( bool __running );

    double pageTime(){return m_pageTime;}
    void setPageTime(double __pageTime);

    double time(){return m_pTcpClient->time();}

    QString socketState(){return m_socketState;}
    QVariantList lastSample(){return m_lastSample;}

    Q_INVOKABLE qulonglong saveData(void);

    Q_INVOKABLE void start(bool __directConnectionToHost = true);
    Q_INVOKABLE void stop();
    Q_INVOKABLE void addPoint(int __t, double __y, double __pageTime, double __yMin, double __yMax);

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
    const static quint32 MAX_DATA_VET = 86400;

    virtual QSGNode * updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData * __updatePaintNodeData);

    Plot2DTCPClient *m_pTcpClient;

    bool m_running;
    bool m_componentReady;
    bool m_pendingStart;
    bool m_pendingDirectStart;

    QTimer *m_pTimer;
    double m_pageTime;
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
    void updateData(uint __trackNum, double *__pDataX, double *__pDataY, int __dataLen, bool __update = true);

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
    Q_PROPERTY(double xMax READ xMax WRITE setXmax NOTIFY limitsChanged)
    Q_PROPERTY(double xMin READ xMin WRITE setXmin NOTIFY limitsChanged)
    Q_PROPERTY(double yMax READ yMax WRITE setYmax NOTIFY limitsChanged)
    Q_PROPERTY(double yMin READ yMin WRITE setYmin NOTIFY limitsChanged)

    // MAIN GRID
    Q_PROPERTY(int numXlines READ numXlines WRITE setNumXlines NOTIFY appearanceChanged)
    Q_PROPERTY(int numYlines READ numYlines WRITE setNumYlines NOTIFY appearanceChanged)
    Q_PROPERTY(double lineWidth READ lineWidth WRITE setLineWidth NOTIFY appearanceChanged)
    Q_PROPERTY(QColor lineColor READ lineColor WRITE setLineColor NOTIFY appearanceChanged)
    Q_PROPERTY(bool stippleEn READ stippleEn WRITE setStippleEn NOTIFY appearanceChanged)
    Q_PROPERTY(uint stippleFactor READ stippleFactor WRITE setStippleFactor NOTIFY appearanceChanged)

    // SUB GRID
    Q_PROPERTY(int numXlinesSub READ numXlinesSub WRITE setNumXlinesSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(int numYlinesSub READ numYlinesSub WRITE setNumYlinesSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(double lineWidthSub READ lineWidthSub WRITE setLineWidthSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(QColor lineColorSub READ lineColorSub WRITE setLineColorSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(bool stippleEnSub READ stippleEnSub WRITE setStippleEnSub NOTIFY appearanceSubChanged)
    Q_PROPERTY(uint stippleFactorSub READ stippleFactorSub WRITE setStippleFactorSub NOTIFY appearanceSubChanged)

public:
    PlotGrid2D( QQuickItem * __pParent = 0 );
    ~PlotGrid2D();

    double xMax(){return m_xMax;}
    double yMax(){return m_yMax;}
    double xMin(){return m_xMin;}
    double yMin(){return m_yMin;}

    int numXlines(){return m_numXlines;}
    int numYlines(){return m_numYlines;}
    double lineWidth(){return m_lineWidth;}
    QColor lineColor(){return m_lineColor;}
    bool stippleEn(){return m_stippleEn;}
    uint stippleFactor(){return m_stippleFactor;}

    int numXlinesSub(){return m_numXlinesSub;}
    int numYlinesSub(){return m_numYlinesSub;}
    double lineWidthSub(){return m_lineWidthSub;}
    QColor lineColorSub(){return m_lineColorSub;}
    bool stippleEnSub(){return m_stippleEnSub;}
    uint stippleFactorSub(){return m_stippleFactorSub;}

    Q_INVOKABLE void setRange(double __xMin, double __xMax, double __yMin, double __yMax);

public slots:
    void setXmax(double __max);
    void setXmin(double __min);
    void setYmax(double __max);
    void setYmin(double __min);

    void setNumXlines(int __numLines);
    void setNumYlines(int __numLines);
    void setLineWidth(double __lWidth);
    void setLineColor(QColor __color);
    void setStippleEn(bool __en);
    void setStippleFactor(uint __factor);

    void setNumXlinesSub(int __numLines);
    void setNumYlinesSub(int __numLines);
    void setLineWidthSub(double __lWidth);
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

    double m_xMax;
    double m_xMin;
    double m_yMax;
    double m_yMin;

    int m_numXlines;
    int m_numYlines;
    QColor m_lineColor;
    double m_lineWidth;
    uint m_stippleFactor;
    bool m_stippleEn;

    int m_numXlinesSub;
    int m_numYlinesSub;
    QColor m_lineColorSub;
    double m_lineWidthSub;
    uint m_stippleFactorSub;
    bool m_stippleEnSub;
};

#endif // Plot2D_H
