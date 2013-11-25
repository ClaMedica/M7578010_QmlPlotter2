/**
  * @file		Graph2D.cpp
  * @brief		2D graph
  *
  * @author		Nicola
  * @date		06/11/2013
  * @version	01.00
*/
#include "Graph2D.h"

/*********************************************************************************
 ******************************** Graph2D ****************************************
 ********************************************************************************/
Graph2D::Graph2D(QObject *__pParent) :
    QObject(__pParent)
{
    connect(this, SIGNAL(settingChanged()), this, SLOT(updateAxes()), Qt::DirectConnection);
}

Graph2D::~Graph2D()
{

}

AxesSettings* Graph2D::getCurrSetting()
{
    return &m_currSetting;
}

qreal Graph2D::getCurrSettingPixX()
{
    return  m_currSetting.xSetting()->getPixels();
}

void Graph2D::clearSetting(AxesSettings *__pSetting)
{
    m_settingStack.clear();
    m_currSetting = *__pSetting;
    emit settingChanged();
}

void Graph2D::pushSetting(AxesSettings *__pSetting)
{
    m_settingStack.push(m_currSetting);
    m_currSetting =  *__pSetting;
    emit settingChanged();
}

void Graph2D::popSetting()
{
    if(m_settingStack.size() > 0)
    {
        m_currSetting = m_settingStack.pop();
        emit settingChanged();
    }
}

void Graph2D::setCurrSetting(AxesSettings *__pSetting)
{
    m_currSetting = *__pSetting;
    emit settingChanged();
}

void Graph2D::setCurrSettingPixX(qreal __pix)
{
    if(m_currSetting.xSetting()->getPixels() != __pix)
    {
        m_currSetting.xSetting()->setPixels(__pix);
        emit settingChanged();
    }
}

qreal Graph2D::getCurrSettingPixY()
{
    return  m_currSetting.ySetting()->getPixels();
}

QSizeF Graph2D::getGridPix()
{
     return  QSizeF(m_currSetting.xSetting()->getPixels(), m_currSetting.ySetting()->getPixels());
}

void Graph2D::setCurrSettingPixY(qreal __pix)
{
    if(m_currSetting.ySetting()->getPixels() != __pix)
    {
        m_currSetting.ySetting()->setPixels(__pix);
        emit settingChanged();
    }
}

void Graph2D::setGridPix(QSizeF __size)
{
    m_currSetting.xSetting()->setPixels(__size.width());
    m_currSetting.ySetting()->setPixels(__size.height());
    emit settingChanged();
}

void  Graph2D::updateAxes()
{

   m_currSetting.xSetting()->updateGridLabels();
   m_currSetting.ySetting()->updateGridLabels();
}


/*********************************************************************************
 ******************************** RealTime2DGraph ********************************
 ********************************************************************************/
RealTime2DGraph::RealTime2DGraph(QObject *__pParent): Graph2D(__pParent)
{
    m_pBuffer = new QVector<qreal>(0);
    m_pPixels = new PointFVect();

    m_bufferSize = 10000;
    m_frq = 1;
    m_period = 1;

    m_pBuffer->reserve(m_bufferSize);
    m_pPixels->vect.reserve(3000);

    m_currentTime = 0.0;
    m_currPixel = QPoint(0,0);
    m_prevPixel = QPoint(-1,0);

    connect(&m_refreshTimer, SIGNAL(timeout()), this, SLOT(refresh()));

    m_refreshTimer.start(20);
}

RealTime2DGraph::~RealTime2DGraph()
{
    delete m_pBuffer;
    delete m_pPixels;
}

void RealTime2DGraph::clearBuffer()
{
    if(m_pBuffer != NULL)
    {
        m_currentTime = 0.0;
        m_pBuffer->clear();
        m_pPixels->vect.clear();
        m_currPixel = QPoint(0,0);
        m_prevPixel = QPoint(-1,0);
        emit trackClear();
    }
}

qreal RealTime2DGraph::getSample(qreal __time)
{
    int index;
    int size = m_pBuffer->size();
    if(size == 0)
        return 0.0;
    if(__time < 0)
        __time = 0;

    index = round(__time*m_frq);
    index = index % size;

    return m_pBuffer->at(index);
}

void RealTime2DGraph::setSamplingFrq(qreal __frq)
{
    if(__frq != m_frq)
    {
        m_currentTime = 0.0;
        m_currPixel = QPoint(0,0);
        m_prevPixel = QPoint(-1,0);
        m_frq = __frq;
        m_period = 1.0/m_frq;
        clearBuffer();
        emit samplingFrqChanged();
    }
}

void RealTime2DGraph::setSamplingPeriod(qreal __period)
{
    if(__period != m_period)
    {
        m_currentTime = 0.0;
        m_currPixel = QPoint(0,0);
        m_prevPixel = QPoint(-1,0);
        m_period = __period;
        m_frq = 1.0/m_period;
        clearBuffer();
        emit samplingFrqChanged();
    }
}

void RealTime2DGraph::setBufferSize(int __size)
{
    if(__size != m_bufferSize && m_pBuffer != NULL)
    {
        clearBuffer();
        if(__size > m_bufferSize)
            m_pBuffer->reserve(__size);

        m_bufferSize = __size;
        emit bufferSizeChanged();
    }
}

 void RealTime2DGraph::append(DoubleVect __sample)
 {
     if(__sample.vect.size() == 0)
         return;

    for (int i = 0; i < __sample.vect.size(); i++)
    {
        if(m_pBuffer->size() >= m_bufferSize)
            m_pBuffer->pop_front();

        m_pBuffer->push_back(__sample.vect.at(i));
        m_currentTime += m_period;
    }
    qreal time = m_currentTime;
    if(m_currentTime > m_currSetting.xSetting()->getPhyMax())
        time =  m_currentTime - m_currSetting.xSetting()->getPhyMin();

    m_currPixel.setX((int)((time)/m_currSetting.xSetting()->getResol()));
    if(m_currPixel.x() > m_currSetting.xSetting()->getPixels()) //we are out of the drawing windows
    {
        m_currSetting.xSetting()->shift(m_currSetting.xSetting()->getRefreshShift());
    }
    redrawPixTrack();
 }

void RealTime2DGraph::redrawPixTrack()
{
    qreal time;
    m_pPixels->vect.clear();
    time = 0;
    m_currPixel = QPoint(0,0);
    m_prevPixel = QPoint(-1,0);
    while (time < (m_currentTime - m_currSetting.xSetting()->getPhyMin()))
    {
        m_currPixel.setX((int)((time)/m_currSetting.xSetting()->getResol()));
        if(m_currPixel.x() != m_prevPixel.x())
        {
            m_currPixel.setY(m_currSetting.ySetting()->toPix(getSample(time+m_currSetting.xSetting()->getPhyMin())));
            m_pPixels->vect.append(QPointF(m_currPixel.x(), m_currPixel.y()));
            m_prevPixel = m_currPixel;
        }

        time+= m_period;
    }
}


void RealTime2DGraph::refresh()
{
   emit redrawGraph();
   m_refreshTimer.start(100);
}
