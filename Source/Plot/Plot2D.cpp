/************************************************************************
*
* Copyright 2010-2012 Jakob Leben (jakob.leben@gmail.com)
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

#include "Plot2D.h"

#include <QSGGeometryNode>
#include <QSGTransformNode>
#include <QSGFlatColorMaterial>
#include <QDebug>



//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
/**
 * @brief Plot2DAbstarct::Plot2DAbstarct
 * @param __pParent
 */
Plot2DAbstarct::Plot2DAbstarct(uint __maxTracks, QQuickItem * __pParent) :
    QQuickItem(__pParent),
    m_xMax( 100.f ),
    m_xMin( -50.f ),
    m_yMax( 200.f ),
    m_yMin( 1.f ),
    m_xAbsoluteMax( 1e10 ),
    m_xAbsoluteMin( -1e10),
    m_yAbsoluteMax( 1e10 ),
    m_yAbsoluteMin( -1e10 ),
    m_dirty_colors( -1e10 ),
    m_dirty_top_node( -1e10 )
{
    setFlag( QQuickItem::ItemHasContents, true );

    if(__maxTracks <= 0)
        __maxTracks = 1;

    m_maxTracks =__maxTracks;
    qDebug()<<"Costruttore tracce"<<m_maxTracks;

    m_pxData = new double*[m_maxTracks];
    m_pyData = new double*[m_maxTracks];
    m_pDataLenght = new int[m_maxTracks];
    m_pEnTrack = new bool[m_maxTracks];
    m_pOwnXData = new bool[m_maxTracks];
    m_pOwnYData = new bool[m_maxTracks];

    m_numOfTracks = 0;
    m_debugIt = 0;
    for (uint i = 0; i < m_maxTracks; i++)
    {
        enableTrack(i, true);
        m_pxData[i] = NULL;
        m_pyData[i] = NULL;
        m_pDataLenght[i] = 0;
        m_pOwnXData[i] = false;
        m_pOwnYData[i] = false;
    }

    m_defaultColors << "red" << "lime" << "blue" << "yellow" << "cyan" << "magenta"
                    << "silver" << "white" << "maroon" << "olive" << "green" << "purple" << "teal" << "navy";
    setTrackColors(m_defaultColors);
}

Plot2DAbstarct::~Plot2DAbstarct()
{
    for (uint i = 0; i < m_maxTracks; ++i)
        setTrackData(i, NULL, NULL, 0, false, false);

    if (m_pxData != NULL) {
        delete[] m_pxData;
        m_pxData = NULL;
    }
    if (m_pyData != NULL) {
        delete[] m_pyData;
        m_pyData = NULL;
    }
    if (m_pDataLenght != NULL) {
        delete[] m_pDataLenght;
        m_pDataLenght = NULL;
    }
    if (m_pEnTrack != NULL) {
        delete[] m_pEnTrack;
        m_pEnTrack = NULL;
    }
    if (m_pOwnXData != NULL) {
        delete[] m_pOwnXData;
        m_pOwnXData = NULL;
    }
    if (m_pOwnYData != NULL) {
        delete[] m_pOwnYData;
        m_pOwnYData = NULL;
    }

}

void Plot2DAbstarct::setXMax( double __f )
{
    double __nf =  (__f > m_xAbsoluteMax) ? m_xAbsoluteMax : __f;
    if(__nf != m_xMax)
    {
        m_xMax = __nf;
        emit limitsChanged();
    }
}

void Plot2DAbstarct::setYMax( double __f )
{
    double __nf = (__f > m_yAbsoluteMax) ? m_yAbsoluteMax : __f;
    if(__nf != m_yMax)
    {
        m_yMax = __nf;
        emit limitsChanged();
    }
}

void Plot2DAbstarct::setXMin( double __f )
{
    double __nf = (__f < m_xAbsoluteMin) ? m_xAbsoluteMin : __f;
    if(__nf != m_xMin)
    {
        m_xMin = __nf;
        emit limitsChanged();
    }
}

void Plot2DAbstarct::setYMin( double __f )
{
    double __nf = (__f < m_yAbsoluteMin) ? m_yAbsoluteMin : __f;
    if(__nf != m_yMin)
    {
        m_yMin = __nf;
        emit limitsChanged();
    }
}

void Plot2DAbstarct::setXAbsoluteMax( double __f )
{
    if(__f != m_xAbsoluteMax)
    {
        m_xAbsoluteMax = __f;
        m_xMax = __f;
        emit limitsChanged();
    }
}

void Plot2DAbstarct::setYAbsoluteMax( double __f )
{
    if(__f != m_yAbsoluteMax)
    {
        m_yAbsoluteMax = __f;
        m_yMax = __f;
        emit limitsChanged();
    }
}

void Plot2DAbstarct::setXAbsoluteMin( double __f )
{
    if(__f != m_xAbsoluteMin)
    {
        m_xAbsoluteMin = __f;
        m_xMin = __f;
        emit limitsChanged();
    }
}

void Plot2DAbstarct::setYAbsoluteMin( double __f )
{
    if(__f != m_yAbsoluteMin)
    {
        m_yAbsoluteMin = __f;
        m_yMin = __f;
        emit limitsChanged();
    }
}

void Plot2DAbstarct::setZoomR(QVariantList __zoomR)
{
    if(__zoomR.size() == 4)
    {
        m_zoomR = __zoomR;
        calculateMaxMin(
                    m_zoomR[0].toDouble(),
                    m_zoomR[1].toDouble(),
                    m_zoomR[2].toDouble(),
                    m_zoomR[3].toDouble());
    }
}

void Plot2DAbstarct::setPlotName(QString __name)
{
    if(__name != m_plotName)
    {
        m_plotName = __name;
        emit plotNameChanged();
    }
}

void Plot2DAbstarct::setTrackColors( const QVariantList & __colors )
{
    if(__colors.size() < m_numOfTracks)//mi basta che ogni traccia abbia almeno un colore
        return;
    //qDebug()<<"aggiorno colori";
    m_colors =__colors;
    m_dirty_colors = true;
    emit appearanceChanged();
    update();
}

void Plot2DAbstarct::setTrackColor(const QVariant & __color, uint __index)
{    
    if((__index < m_maxTracks) && (__color.toString() != "none"))
    {
        //qDebug()<<"Nuovo colore"<<__color;
        m_colors.replace(__index, __color);
        m_dirty_colors = true;
        emit appearanceChanged();
        update();
    }
}

void Plot2DAbstarct::setLineWidth(QVariantList __width)
{
    if(__width != m_lineWidth)
    {
        m_lineWidth = __width;
        emit appearanceChanged();
        update();
    }
}

void Plot2DAbstarct::setMaxTracks(uint __n)
{
    if((__n != m_maxTracks) && (__n < DEFAULT_MAX_TRACKS))
    {
        //qDebug()<<"cambio max track da"<<m_maxTracks<<" a "<<__n;
        m_maxTracks = __n;
        emit maxTracksChanged();
        update();
    }
}

QVariantList Plot2DAbstarct::trackInfo(QString __infoType, double __parameter, int __index)
{
    QVariantList list;

    if(__infoType == "names")
    {
        foreach (QString name, m_trackNames) {
            list << name;
        }
    }

    if(__infoType == "colors")
    {
        return m_colors;
    }

    if(__infoType == "values")
    {//voglio avere una lista ordinata dei valori ad un determinato istante di tempo
        //tutte le tracce o solo una?
        if(__index == -1)
        {//allora su tutte le tracce
            for(uint i = 0; i < m_maxTracks; i++)
            {
                if(m_pEnTrack[i] && m_pxData != NULL)
                {//se la traccia è abilitata e c'è qualcosa scritto dentro
                    if(m_pxData[i] != NULL)
                    {
                        int j = 0;
                        do {
                            j++;
                        } while((j < m_pDataLenght[i]) && __parameter>m_pxData[i][j]);
                        //ora conosco l'indice calcoliamoci il valore
                        double perc = (__parameter - m_pxData[i][j - 1]) / (m_pxData[i][j] - m_pxData[i][j - 1]);
                        double v = m_pyData[i][j - 1] + perc * (m_pyData[i][j] - m_pyData[i][j - 1]);
                        list.append(QString::number(v, 'f', 0));
                    }
                }
            }
        }
        else
        {
            if(m_pEnTrack[__index] && m_pxData != NULL)
            {//se la traccia è abilitata e c'è qualcosa scritto dentro
                if(m_pxData[__index] != NULL)
                {
                    int j = 0;
                    do {
                        j++;
                    } while( j < m_pDataLenght[__index] && __parameter>m_pxData[__index][j]);
                    //ora conosco l'indice calcoliamoci il valore
                    double perc = (__parameter-m_pxData[__index][j-1]) / (m_pxData[__index][j] - m_pxData[__index][j-1]);
                    double v = m_pyData[__index][j-1] + perc * (m_pyData[__index][j] - m_pyData[__index][j-1]);
                    list.append(v);
                }
            }
        }
    }
    return list;
}

void Plot2DAbstarct::geometryChanged(const QRectF & __newGeometry, const QRectF & __oldGeometry)
{
    m_transform.setSize( width(), height() );
    QQuickItem::geometryChanged( __newGeometry, __oldGeometry);
}

void Plot2DAbstarct::setTrackData(uint __index, double *__pxData, double *__pyData, int __dataLen, bool __ownX, bool __ownY)
{
    if (__index >= m_maxTracks)
        return;

    if (m_pOwnXData[__index] && m_pxData[__index] != NULL && m_pxData[__index] != __pxData)
        delete[] m_pxData[__index];

    if (m_pOwnYData[__index] && m_pyData[__index] != NULL && m_pyData[__index] != __pyData)
        delete[] m_pyData[__index];

    m_pxData[__index] = __pxData;
    m_pyData[__index] = __pyData;
    m_pDataLenght[__index] = __dataLen;
    m_pOwnXData[__index] = __ownX;
    m_pOwnYData[__index] = __ownY;
}

void Plot2DAbstarct::calculateMaxMin(double __xOriZ, double __yOriZ, double __wRectZ, double __hRectZ)
{
    double xMax, xMin;
    double yMax, yMin;
    double xSpan = m_transform.xMax() - m_transform.xMin();
    double ySpan = m_transform.yMax() - m_transform.yMin();

    //        qDebug() <<"m_trasform -> "<<m_transform.xMax()
    //                <<m_transform.xMin()
    //               <<m_transform.yMax()
    //              <<m_transform.yMin()
    //             <<m_transform.width()
    //            <<m_transform.height();


    xMin = ((__xOriZ / m_transform.width()) * xSpan) + m_transform.xMin();
    xMax = (((__xOriZ + __wRectZ) / m_transform.width()) * xSpan) + m_transform.xMin();
    yMax = ((1.0-(__yOriZ / m_transform.height())) * ySpan) + m_transform.yMin();
    yMin = ((1.0-(__yOriZ + __hRectZ) / m_transform.height()) * ySpan) + m_transform.yMin();

    if(__wRectZ == m_transform.width() && __hRectZ == m_transform.height())
    {
        //mi sto muovendo quindi non sto zoomando e le distanze
        //devono rimanere quelle
        if(xMin < m_xAbsoluteMin && xMax < m_xAbsoluteMax)
        {
            xMin = m_xAbsoluteMin;
            xMax = xMin+xSpan;
        }

        if(xMax > m_xAbsoluteMax && xMin > m_xAbsoluteMin)
        {
            xMax = m_xAbsoluteMax;
            xMin = xMax - xSpan;
        }

        if(yMin < m_yAbsoluteMin && yMax < m_yAbsoluteMax)
        {
            yMin = m_yAbsoluteMin;
            yMax = yMin + ySpan;
        }

        if(yMax > m_yAbsoluteMax && yMin > m_yAbsoluteMin)
        {
            yMax = m_yAbsoluteMax;
            yMin = yMax-ySpan;
        }
    }
    else
    {
        //sto zoomando quindi controllo di non sforare i massimi
        if(xMin < m_xAbsoluteMin) xMin = m_xAbsoluteMin;
        if(xMax > m_xAbsoluteMax) xMax = m_xAbsoluteMax;
        if(yMin < m_yAbsoluteMin) yMin = m_yAbsoluteMin;
        if(yMax > m_yAbsoluteMax) yMax = m_yAbsoluteMax;
    }

    if(xMax != m_xMax || xMin != m_xMin || yMax != m_yMax || yMin != m_yMin)
    {
        m_xMax = xMax;
        m_xMin = xMin;
        m_yMax = yMax;
        m_yMin = yMin;
        emit limitsChanged();
    }
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
/**
 * @brief Plot2DRealTime::Plot2DRealTime
 * @param __pParent
 */
Plot2DRealTime::Plot2DRealTime( uint __maxTracks, QQuickItem * __pParent) :
    Plot2DAbstarct(__maxTracks, __pParent),
    m_running(false),
    m_componentReady(false),
    m_pendingStart(false),
    m_pendingDirectStart(true),
    m_pageTime(60)//sec
{

    qDebug("costruttore Plot2REealTime");
    setFlag( QQuickItem::ItemHasContents, true );
    m_pTcpClient = nullptr;
    m_pTcpClient = new Plot2DTCPClient(QHostAddress::LocalHost, 2000, __maxTracks);
    m_pTcpClient->setTransform(&m_transform);
    m_pTimer = new QTimer( this );
    m_pTimer->setInterval( 100 );

    connect( m_pTimer, SIGNAL( timeout() ), this, SLOT( pullData() ) );
    connect(m_pTcpClient, SIGNAL(disconnectFromHost()), this, SLOT(onDisconnectFromHost()));
    connect(m_pTcpClient, SIGNAL(tcpError(QAbstractSocket::SocketError)), this, SLOT(onTcpError(QAbstractSocket::SocketError)));
}

Plot2DRealTime::~Plot2DRealTime()
{
    stop();

    if (m_pTcpClient != NULL) {
         delete m_pTcpClient;
         m_pTcpClient = NULL;
     }
    if (m_pTimer != NULL) {
         delete m_pTimer;
         m_pTimer = NULL;
     }

    qDebug("distruttore Plot2REealTime");
}

void Plot2DRealTime::setServerPort( int __port )
{
    if( m_running ) {
        qWarning( "Plot2D: Can not change server port while running!" );
        return;
    }
    m_pTcpClient->setHostPort(__port);
    emit serverChanged();
}

void Plot2DRealTime::setServerAddress( QString __address )
{
    if( m_running ) {
        qWarning( "Plot2D: Can not change server address while running!" );
        return;
    }
    QHostAddress addr = QHostAddress(__address);
    m_pTcpClient->setHostAddress(addr);
    emit serverChanged();
}

double Plot2DRealTime::samplingFrq()
{
    return m_pTcpClient->sampledSignal(0)->frq();
}

void Plot2DRealTime::setSamplingFrq(double __frq)
{
    if(m_pTcpClient->sampledSignal(0)->frq() != __frq)
    {
        for (uint i = 0; i < m_maxTracks; i++)
        {
            m_pTcpClient->sampledSignal(i)->setFrq(__frq);
            m_pTcpClient->sampledSignal(i)->clear();
        }
        emit samplingFrqChanged();
    }
}
void Plot2DRealTime::setPageTime(double __pageTime)
{
    if(__pageTime != m_pageTime)
    {
        m_pageTime = __pageTime;
        if(m_pTcpClient != NULL)
        {
            if(m_pTcpClient->time() < m_pageTime)
                m_transform.setLimitsX(m_pageTime, 0.f);
            else
                m_transform.setLimitsX(m_pTcpClient->time(), m_pTcpClient->time() - m_pageTime);
        }
        emit pageTimeChanged();
    }
}

qulonglong Plot2DRealTime::saveData()
{
    QVector<MSignal*> *vec=new QVector<MSignal*>;

    MSignal *sig;
    for(uint i = 0; i < m_maxTracks; i++)
    {
        if(m_pDataLenght[i] > 0)
        {
            sig = new MSignal;

            sig->resize(m_pDataLenght[i]);
            for(int k = 0; k < m_pDataLenght[i]; k++)
                sig[k] = m_pyData[i][k];

            sig->setSamplingFrequency(2000);
            sig->setT0(m_pxData[i][0]);
            sig->setName("Track_"+QString::number(i));
            sig->normalize();
            vec->append(sig);
        }
    }

    return (qulonglong)vec;
}

int Plot2DRealTime::updateInterval() const
{
    return m_pTimer->interval();
}

void Plot2DRealTime::setUpdateInterval( int interval )
{
    m_pTimer->setInterval( qMax(0, interval) );
    emit updateIntervalChanged();
}

void Plot2DRealTime::setRunning( bool __running )
{
    if (__running == m_running)
        return;

    if (__running)
        start(true);
    else
        stop();

    if (m_pendingStart)
        return;

    if (m_running != __running)
        emit runningChanged(m_running);
}

void Plot2DRealTime::start(bool __directConnectionToHost)
{
    if (!m_componentReady)
    {
        m_pendingStart = true;
        m_pendingDirectStart = __directConnectionToHost;
        return;
    }

    if( m_running ) return;

    if (__directConnectionToHost)
    {
        m_pTcpClient->connectToHost();
        if(!m_pTcpClient->waitForConnected(1000))
        {
            setSocketState();
            qDebug( "Plot2D: start(), can NOT connect to HOST, ip: %s, port: %d", m_pTcpClient->hostAddress().toString().toUtf8().data(), m_pTcpClient->hostPort());
            //stop();
            return;
        }

        qDebug( "Plot2D: start(), connected to HOST, ip: %s, port: %d", m_pTcpClient->hostAddress().toString().toUtf8().data(), m_pTcpClient->hostPort());
        setSocketState();
    }

    m_pTimer->start();
    m_running = true;

    emit runningChanged(m_running);
}

void Plot2DRealTime::componentComplete()
{
    QQuickItem::componentComplete();
    m_componentReady = true;

    if (m_pendingStart)
    {
        bool directStart = m_pendingDirectStart;
        m_pendingStart = false;
        start(directStart);
    }
}

void Plot2DRealTime::stop()
{
    // Avoid blocking the UI for 30s (Qt default) when the socket refuses to
    // disconnect. Use a short timeout instead and proceed with teardown even
    // if the TCP stack does not respond.
    m_pTcpClient->disconnectToHost();
    if(!m_pTcpClient->waitForDisconnected())

    if (m_pTcpClient->getSocketState() != QAbstractSocket::UnconnectedState)
    {
        qDebug("Plot2D: stop(), can NOT disconnected from HOST, ip: %s, port: %d", m_pTcpClient->hostAddress().toString().toUtf8().data(), m_pTcpClient->hostPort());
        const int kDisconnectTimeoutMs = 500;
        if(!m_pTcpClient->waitForDisconnected(kDisconnectTimeoutMs))
        {
            qWarning("Plot2D: stop(), disconnect timeout after %d ms (ip: %s, port: %d)",
                     kDisconnectTimeoutMs,
                     m_pTcpClient->hostAddress().toString().toUtf8().data(),
                     m_pTcpClient->hostPort());
        }
    }
    m_pTimer->stop();

    // Release buffered samples to avoid keeping stale data from previous
    // connections when the plotter is restarted multiple times.
    for (uint i = 0; i < m_maxTracks; ++i)
    {
        SampledSignal *sig = m_pTcpClient->sampledSignal(i);
        if (sig != NULL)
            sig->clear();
    }

    setSocketState();
    m_running = false;

    emit runningChanged(m_running);
}

void Plot2DRealTime::addPoint(int __t, qreal __y, qreal __pageTime, qreal __yMin, qreal __yMax)
{
    m_pDataLenght[0] = __t + 1;

    if (m_pxData[0] == NULL)
    {
        m_pxData[0] = new qreal[MAX_DATA_VET];
        m_pOwnXData[0] = true;
    }
    if (m_pyData[0] == NULL)
    {
        m_pyData[0] = new qreal[MAX_DATA_VET];
        m_pOwnYData[0] = true;
    }

    m_pxData[0][__t] = (qreal)__t;
    m_pyData[0][__t] = __y;

    m_lastSample.clear();
    m_lastSample<<(qreal)__t<<__y;

    setYMin(__yMin);
    setYMax(__yMax);
    setPageTime(__pageTime);

    m_pTcpClient->setTime(__t);

    if(m_pTcpClient->time() < m_pageTime)
        m_transform.setLimitsX(m_pageTime, 0.f);
    else
        m_transform.setLimitsX(m_pTcpClient->time(), m_pTcpClient->time() - m_pageTime);

    emit pageTimeChanged();
    emit lastSampleChanged();
    update();
    emit timeChanged();
}

\

void Plot2DRealTime::setSocketState()
{
    QString str = QString().sprintf("%d:%d", m_pTcpClient->getSocketState(), m_pTcpClient->getSocketError());
    if(m_socketState != str)
    {
        m_socketState = str;
        emit socketStateChanged();
    }
}

void Plot2DRealTime::onDisconnectFromHost()
{
    qDebug("Plot2D: stop(), can NOT disconnected from HOST, ip: %s, port: %d", m_pTcpClient->hostAddress().toString().toUtf8().data(), m_pTcpClient->hostPort());
    m_pTimer->stop();

    setSocketState();
    m_running = false;

    emit runningChanged(m_running);
}

void Plot2DRealTime::onTcpError(QAbstractSocket::SocketError __err)
{
    qDebug( "Plot2D: onTcpError(),%d", __err);
    m_pTimer->stop();

    setSocketState();
    m_running = false;

    emit runningChanged(m_running);
}

void Plot2DRealTime::pullData()
{
    double  locPageTime = m_pageTime;
    m_lastSample.clear();
    bool lastSampleUpdated = false;
    for(uint i = 0; i < m_maxTracks; i++)
    {
        SampledSignal *pS  = m_pTcpClient->sampledSignal(i);
        if ( pS != NULL)
        {
            double *pxData = NULL;
            double *pyData = NULL;
            int dataLength = 0;
            pS->getLastMsec(locPageTime, pxData, pyData, dataLength);
            setTrackData(i, pxData, pyData, dataLength, false, false);
            if (dataLength > 0) {
                m_lastSample<<pxData[dataLength-1]<<pyData[dataLength-1];
                lastSampleUpdated = true;
            }
            //qDebug()<<"pullData"<<i<<locPageTime<<m_lastSample;

        }
        else
        {
            setTrackData(i, NULL, NULL, 0, false, false);
        }
    }

    if (lastSampleUpdated)
        emit lastSampleChanged();

    setSocketState();
    update();
    emit timeChanged();
}

QSGNode * Plot2DRealTime::updatePaintNode(QSGNode * __oldNode,
                                          UpdatePaintNodeData *)
{
    if (!m_running) {
        delete __oldNode;
        __oldNode = 0;
        return 0;
    }

    if (m_dirty_top_node) {
        delete __oldNode;
        __oldNode = 0;
        m_dirty_top_node = false;
    }

    XYPlotter *node = static_cast<XYPlotter*>(__oldNode);
    if (!node)
        node = new XYPlotter(m_maxTracks);

    node->setSize( width(), height() );
    m_transform.setSize( width(), height() );
    if(m_pTcpClient->time() < m_pageTime)
    {
        node->setLimitsX(m_pageTime, 0.f);
        m_transform.setLimitsX(m_pageTime, 0.f);
    }
    else
    {
        node->setLimitsX(m_pTcpClient->time(), m_pTcpClient->time() - m_pageTime);
        m_transform.setLimitsX(m_pTcpClient->time(), m_pTcpClient->time() - m_pageTime);
    }
    node->setLimitsY(m_yMax, m_yMin);
    m_transform.setLimitsY(m_yMax, m_yMin);

    for(uint i = 0; i < m_maxTracks; i++)
    {
        if(m_pDataLenght[i] != 0 && m_pxData[i] != NULL && m_pyData[i] != NULL && m_pEnTrack[i])
        {
            double w = 1;
            if(lineWidth().at(i).toDouble() > 0)
                w = lineWidth().at(i).toDouble();
            node->setChannelLineWidth(i, w);
            node->setChannelData(  i,
                                   m_pxData[i],
                                   m_pyData[i],
                                   m_pDataLenght[i] );

            if (m_dirty_colors && ((int)i < m_colors.count()))
                node->setChannelColor(i, m_colors[i].value<QColor>() );            
        }
    }
    return node;
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
Plot2DStationary::Plot2DStationary(uint __maxTracks, QQuickItem *__pParent) :
    Plot2DAbstarct(__maxTracks, __pParent)
{
    connect(this, SIGNAL(limitsChanged()), this, SLOT(update()));
    connect(this, SIGNAL(appearanceChanged()), this, SLOT(update()));
}

Plot2DStationary::~Plot2DStationary()
{
}

void Plot2DStationary::drawTrack(QVariantList __track, int __index)
{
    //ci arriva il pacchetto e noi lo spacchettiamo iniziamo col nome
    if(__track.contains("descr"))
    {
        if(m_trackNames.contains(__track.at(__track.indexOf("descr") + 1).toString()))
        {
            qDebug() << "Track already present with this name";
            return;
        }
        else
        {
            m_trackNames << __track.at(__track.indexOf("descr") + 1).toString();
        }
    }

    if(__track.contains("color"))
    {
        if(__index != -1)
            setTrackColor(__track.at(__track.indexOf("color") + 1), __index);
        else
            setTrackColor(__track.at(__track.indexOf("color") + 1), m_numOfTracks);
    }
    if(__track.contains("pointer"))
    {
        MSignal *__t=(MSignal*)__track.at(__track.indexOf("pointer") + 1).toULongLong();

        if(__t->getT0() < m_xAbsoluteMin)
            setXAbsoluteMin(__t->getT0());
        if(__t->getDuration() > m_xAbsoluteMax)
            setXAbsoluteMax(__t->getDuration());
        if(__t->getInfLim() < m_yAbsoluteMin)
            setYAbsoluteMin(__t->getInfLim());
        if(__t->getSupLim() > m_yAbsoluteMax)
            setYAbsoluteMax(__t->getSupLim());

        //qDebug()<<"TRACCE"<<m_numOfTracks<<__t->getDuration()<<m_xAbsoluteMin<<m_xAbsoluteMax<<m_yAbsoluteMin<<m_yAbsoluteMax;

        //mi costruisco l'array delle x

        double *xdata = new double[__t->size()];
        for(int i = 0; i < __t->size(); i++)
            xdata[i] = i * __t->getSamplingPeriod();

        if(__index != -1)
            updateData(__index, xdata, __t->data(), __t->size());
        else
            updateData(m_numOfTracks, xdata, __t->data(), __t->size());
    }
}

void Plot2DStationary::clearGraph()
{
    for(uint i = 0; i < m_maxTracks; i++)
    {
        setTrackData(i, NULL, NULL, 0, false, false);
    }

    m_numOfTracks = 0;
    update();
}

void Plot2DStationary::updateData(uint __trackNum, double *__pDataX, double *__pDataY, int __dataLen, bool __update)
{
    if(__trackNum >= m_maxTracks)
        return;
    m_numOfTracks++;

    setTrackData(__trackNum, __pDataX, __pDataY, __dataLen-1, true, false);
    if(__update)
        update();
}

QSGNode * Plot2DStationary::updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData *)
{
    //qDebug()<<"update"+m_plotName;
    if (m_dirty_top_node) {
       // qDebug()<<"cancello __oldNode";
        delete __oldNode;
        __oldNode = 0;
        m_dirty_top_node = false;
    }

    XYPlotter *node = static_cast<XYPlotter *>(__oldNode);
    if (!node)
        node = new XYPlotter(m_maxTracks);

    node->setSize( width(), height() );
    m_transform.setSize( width(), height() );

    node->setLimitsX(m_xMax, m_xMin);
    m_transform.setLimitsX(m_xMax, m_xMin);
    node->setLimitsY(m_yMax, m_yMin);
    m_transform.setLimitsY(m_yMax, m_yMin);

    for(uint i = 0; i < m_maxTracks; i++)
    {
        if(m_pDataLenght[i]  > 0 && m_pxData[i] != NULL && m_pyData[i] != NULL && m_pEnTrack[i])
        {
            node->setChannelData(  i,
                                   m_pxData[i],
                                   m_pyData[i],
                                   m_pDataLenght[i] );

            double w = 1;
            if(lineWidth().at(i).toDouble() > 0)
                w = lineWidth().at(i).toDouble();
            node->setChannelLineWidth(i, w);

            if (m_dirty_colors && ((int)i < m_colors.count()))
                node->setChannelColor(i, m_colors[i].value<QColor>() );
        }
    }

    return node;
}

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
PlotGrid2D::PlotGrid2D( QQuickItem * __pParent) :
    QQuickItem(__pParent),
    m_xMax(100),
    m_xMin(0),
    m_yMax(200),
    m_yMin(0),
    m_numXlines(6),
    m_numYlines(10),
    m_lineColor(Qt::white),
    m_lineWidth(1.f),
    m_stippleFactor(4),
    m_stippleEn(false),
    m_lineWidthSub(1),
    m_stippleFactorSub(4),    
    m_stippleEnSub(false)
{
    setFlag( QQuickItem::ItemHasContents, true );
    m_dirty_top_node = true;
    m_dirty_colors = true;

}

PlotGrid2D::~PlotGrid2D()
{
}

void PlotGrid2D::setXmax(double __max)
{
    if(__max == m_xMax)
        return;
    m_xMax = __max;
    emit limitsChanged();
    update();
}

void PlotGrid2D::setXmin(double __min)
{
    if(__min == m_xMin)
        return;
    m_xMin = __min;
    emit limitsChanged();
    update();
}

void PlotGrid2D::setYmax(double __max)
{
    if(__max == m_yMax)
        return;
    m_yMax = __max;
    emit limitsChanged();
    update();
}

void PlotGrid2D::setYmin(double __min)
{
    if(__min == m_yMin)
        return;
    m_yMin = __min;
    emit limitsChanged();
    update();
}

void PlotGrid2D::setNumXlines(int __numLines)
{
    if(__numLines == m_numXlines)
        return;
    m_numXlines = __numLines;
    emit appearanceChanged();
    update();
}

void PlotGrid2D::setNumYlines(int __numLines)
{
    if(__numLines == m_numYlines)
        return;
    m_numYlines = __numLines;
    emit appearanceChanged();
    update();
}

void PlotGrid2D::setLineWidth(double __lWidth)
{
    if(__lWidth == m_lineWidth)
        return;
    m_lineWidth = __lWidth;
    emit appearanceChanged();
    update();
}

void PlotGrid2D::setLineColor(QColor __color)
{
    if(__color == m_lineColor)
        return;
    m_lineColor = __color;
    emit appearanceChanged();
    update();
}

void PlotGrid2D::setStippleEn(bool __en)
{
    if(__en == m_stippleEn)
        return;
    m_stippleEn = __en;
    emit appearanceChanged();
    update();
}

void PlotGrid2D::setStippleFactor(uint __factor)
{
    if(__factor == m_stippleFactor)
        return;
    m_stippleFactor = __factor;
    emit appearanceChanged();
    update();
}

void PlotGrid2D::setNumXlinesSub(int __numLines)
{
    if(__numLines == m_numXlinesSub)
        return;
    m_numXlinesSub = __numLines;
    emit appearanceSubChanged();
    update();
}

void PlotGrid2D::setNumYlinesSub(int __numLines)
{
    if(__numLines == m_numYlinesSub)
        return;
    m_numYlinesSub = __numLines;
    emit appearanceSubChanged();
    update();
}

void PlotGrid2D::setLineWidthSub(double __lWidth)
{
    if(__lWidth == m_lineWidthSub)
        return;
    m_lineWidthSub = __lWidth;
    emit appearanceSubChanged();
    update();
}

void PlotGrid2D::setRange(double __xMin, double __xMax, double __yMin, double __yMax)
{
    setXmin(__xMin);
    setXmax(__xMax);
    setYmin(__yMin);
    setYmax(__yMax);
    emit limitsChanged();
    update();
}

void PlotGrid2D::setLineColorSub(QColor __color)
{
    if(__color == m_lineColorSub)
        return;
    m_lineColorSub = __color;
    emit appearanceSubChanged();
    update();
}

void PlotGrid2D::setStippleEnSub(bool __en)
{
    if(__en == m_stippleEnSub)
        return;

    m_stippleEnSub = __en;
    emit appearanceSubChanged();
    update();
}

void PlotGrid2D::setStippleFactorSub(uint __factor)
{
    if(__factor == m_stippleFactorSub)
        return;
    m_stippleFactorSub = __factor;
    emit appearanceSubChanged();
    update();
}


QSGNode * PlotGrid2D::updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData *)
{
    if (m_dirty_top_node) {
        delete __oldNode;
        __oldNode = 0;
        m_dirty_top_node = false;
    }

    XYGridPlotter *node = static_cast<XYGridPlotter*>(__oldNode);

    if(!node)
        node = new XYGridPlotter;

    node->setSize( width(), height() );
    node->setLimitsX(m_xMax, m_xMin);
    node->setLimitsY(m_yMax, m_yMin);

    node->setColor(m_lineColor);
    node->setLineWidth(m_lineWidth);
    node->setGridNumXlines(m_numXlines);
    node->setGridNumYlines(m_numYlines);
    node->stippleEnable(m_stippleEn, m_stippleFactor);

    node->setColorSub(m_lineColorSub);
    node->setLineWidthSub(m_lineWidthSub);

    node->setGridNumXlinesSub(m_numXlinesSub);
    node->setGridNumYlinesSub(m_numYlinesSub);
    node->stippleEnableSub(m_stippleEnSub, m_stippleFactorSub);

    m_dirty_colors = false;

    return node;
}
