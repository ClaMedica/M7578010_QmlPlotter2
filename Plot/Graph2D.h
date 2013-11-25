/**
  * @file		Graph2D.h
  * @brief		2D graph
  *
  * @author		Nicola
  * @date		06/11/2013
  * @version	01.00
*/
#ifndef GRAPH2D_H
#define GRAPH2D_H

#include <QObject>
#include <QStringList>
#include <QDateTime>
#include <QStack>
#include <QSizeF>
#include <QVector>
#include <QPoint>
#include <math.h>
#include "AxisSettings.h"
#include "Vect.h"
#include <QTimer>
/**
 * @brief The Graph2D class
 */
class Graph2D : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QSizeF pixSize READ getGridPix WRITE setGridPix NOTIFY settingChanged)
    Q_PROPERTY(qreal pixX READ getCurrSettingPixX WRITE setCurrSettingPixX NOTIFY settingChanged)
    Q_PROPERTY(qreal pixY READ getCurrSettingPixY WRITE setCurrSettingPixY NOTIFY settingChanged)
    Q_PROPERTY(AxesSettings* currSetting READ getCurrSetting WRITE setCurrSetting NOTIFY settingChanged)

public:
    explicit Graph2D(QObject *__pParent = 0);
    ~Graph2D();

    AxesSettings* getCurrSetting();
    qreal getCurrSettingPixX();
    qreal getCurrSettingPixY();
    QSizeF getGridPix();

signals:
    void settingChanged();

public slots:
    void clearSetting(AxesSettings *__pSetting);
    void pushSetting(AxesSettings *__pSetting);
    void popSetting();

    void setCurrSetting(AxesSettings *__pSetting);
    void setCurrSettingPixX(qreal __pix);
    void setCurrSettingPixY(qreal __pix);
    void setGridPix(QSizeF __size);

    void  updateAxes();

protected:
    QStack<AxesSettings> m_settingStack;
    AxesSettings m_currSetting;

private:

};

/**
 * @brief The RealTime2DGraph class
 */
class RealTime2DGraph: public Graph2D
{
    Q_OBJECT

    Q_PROPERTY(qreal frq READ getSamplingFrq WRITE setSamplingFrq NOTIFY samplingFrqChanged)
    Q_PROPERTY(qreal period READ getSamplingPeriod WRITE setSamplingPeriod NOTIFY samplingFrqChanged)
    Q_PROPERTY(int bufferSize READ getBufferSize WRITE setBufferSize NOTIFY bufferSizeChanged)
    Q_PROPERTY(PointFVect* trackPix READ getTrackPix NOTIFY trackPixChanged)

public:
    explicit RealTime2DGraph(QObject *__pParent = 0);
    ~RealTime2DGraph();

    qreal getSamplingFrq(){return m_frq;}
    qreal getSamplingPeriod(){return m_period;}
    int getBufferSize(){return m_bufferSize;}
    PointFVect* getTrackPix(){return m_pPixels;}

    qreal getSample(qreal __time);

    Q_INVOKABLE QPoint getCurrentPixel(){return m_currPixel;}

    void clearBuffer();

signals:
    void samplingFrqChanged();
    void bufferSizeChanged();
    void trackAppendPix(QPointF __point);
    void trackPixChanged();
    void redrawGraph();
    void trackClear();

public slots:
    void setSamplingFrq(qreal __frq);
    void setSamplingPeriod(qreal __period);
    void setBufferSize(int __size);

    void append(DoubleVect __sample);
    void redrawPixTrack();

protected slots:
    void refresh();

protected:
    qreal m_frq;    /*< Sampling frequency, Hz*/
    qreal m_period; /*< Sampling period, second*/

    int m_bufferSize;               /*< buffer size*/
    QVector <qreal> *m_pBuffer;     /*< samples' buffer*/
    PointFVect* m_pPixels;            /*< pixels' buffer*/
    qreal m_currentTime;
    QPoint m_currPixel; /*<Pixel currently drawn*/
    QPoint m_prevPixel; /*<Previous Pixel drawn*/

    QTimer m_refreshTimer;
private:

};

#endif // GRAPH2D_H










