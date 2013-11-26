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

Plot2D::Plot2D( QQuickItem * __pParent) :
    QQuickItem(__pParent),
    m_running(false),
    m_xMax( 100.f ),
    m_xMin( -50.f ),
    m_yMax( 200.f ),
    m_yMin( 1.f ),
    m_pageTime(30),//sec
    m_mode( XYMode ),
    m_lineWidth(1.f)
{
    setFlag( QQuickItem::ItemHasContents, true );

    for (int i = 0; i < MAX_TRACKS; i++)
    {
        m_pxData = NULL;
        m_pyData = NULL;
        m_dataLenght = 0;
    }
    m_pTcpClient = new Plot2DTCPClient(QHostAddress::LocalHost, 2000, MAX_TRACKS);
    m_pTcpClient->setTransform(&m_transform);
    m_pTimer = new QTimer( this );
    m_pTimer->setInterval( 50 );
    connect( m_pTimer, SIGNAL( timeout() ), this, SLOT( pullData() ) );
}

Plot2D::~Plot2D()
{
    stop();
}

void Plot2D::setServerPort( int __port )
{
    if( m_running ) {
        qWarning( "Plot2D: Can not change server port while running!" );
        return;
    }
    m_pTcpClient->setHostPort(__port);
    emit serverChanged();
}

void Plot2D::setServerAddress( QString __address )
{
    if( m_running ) {
        qWarning( "Plot2D: Can not change server address while running!" );
        return;
    }
    QHostAddress addr = QHostAddress(__address);
    m_pTcpClient->setHostAddress(addr);
    emit serverChanged();
}

float Plot2D::samplingFrq()
{
    return m_pTcpClient->sampledSignal(0)->frq();
}

void Plot2D::setSamplingFrq(float __frq)
{
    if(m_pTcpClient->sampledSignal(0)->frq() != __frq)
    {
        for (int i = 0; i < MAX_TRACKS; i++)
        {
            m_pTcpClient->sampledSignal(i)->setFrq(__frq);
            m_pTcpClient->sampledSignal(i)->clear();
        }
        emit samplingFrqChanged();
    }
}

void Plot2D::setXMax( float __f )
{
    if(__f != m_xMax)
    {
        m_xMax = __f;
        m_transform.setLimitsX(m_xMax, m_xMin);
        emit limitsChanged();
    }
}

void Plot2D::setYMax( float __f )
{
    if(__f != m_yMax)
    {
        m_yMax = __f;
        m_transform.setLimitsY(m_yMax, m_yMin);
        emit limitsChanged();
    }
}

void Plot2D::setXMin( float __f )
{
    if(__f != m_xMin)
    {
        m_xMin = __f;
        m_transform.setLimitsX(m_xMax, m_xMin);
        emit limitsChanged();
    }
}

void Plot2D::setYMin( float __f )
{
    if(__f != m_yMin)
    {
        m_yMin = __f;
        m_transform.setLimitsY(m_yMax, m_yMin);
        emit limitsChanged();
    }
}

void Plot2D::setPageTime(float __pageTime)
{
    if(__pageTime != m_pageTime)
    {
         m_pageTime = __pageTime;
         emit pageTimeChanged();
    }
}

void Plot2D::setTrackColors( const QVariantList & __colors )
{
    m_colors =__colors;
    m_dirty_colors = true;
    emit appearanceChanged();
    update();
}

void Plot2D::setLineWidth(float __width)
{
    if(__width <= 0.0)
        __width = 1.0;
    if(__width != m_lineWidth)
    {
        m_lineWidth = __width;
        emit appearanceChanged();
        update();
    }
}

int Plot2D::updateInterval() const {
    return m_pTimer->interval();
}

void Plot2D::setUpdateInterval( int interval ) {
    m_pTimer->setInterval( qMax(0, interval) );
    emit updateIntervalChanged();
}

void Plot2D::setRunning( bool __running )
{
    if (__running)
        start();
    else
        stop();
    emit runningChanged(__running);
}

void Plot2D::start()
{
    if( m_running ) return;

    m_pTcpClient->connectToHost();
    if(!m_pTcpClient->waitForConnected())
    {
        qDebug( "Plot2D: start(), can NOT connect to HOST, ip: %s, port: %d", m_pTcpClient->hostAddress().toString().toUtf8().data(), m_pTcpClient->hostPort());
        stop();
        return;
    }

    m_pTimer->start();
    m_running = true;

    emit runningChanged(m_running);
}

void Plot2D::stop()
{

    m_pTcpClient->disconnectToHost();
    if(!m_pTcpClient->waitForDisconnected())
    {
        qDebug("Plot2D: stop(), can NOT disconnected from HOST, ip: %s, port: %d", m_pTcpClient->hostAddress().toString().toUtf8().data(), m_pTcpClient->hostPort());
    }
    m_pTimer->stop();

    m_running = false;

    emit runningChanged(m_running);
}

void Plot2D::pullData()
{
        float  locPageTime = m_pageTime*1000;

        for(int i= 0; i < MAX_TRACKS; i++)
        {
            SampledSignal *pS  = m_pTcpClient->sampledSignal(i);
            if ( pS != NULL)
            {
                pS->getLastMsec(locPageTime, m_pxData, m_pyData, m_dataLenght);
            }else
            {
                m_pxData = NULL;
                m_pyData = NULL;
                m_dataLenght = 0;
            }
        }
        update();
        emit timeChanged();
}

QSGNode * Plot2D::updatePaintNode(QSGNode * __oldNode,
                                         UpdatePaintNodeData *)
{
    if (!m_running) {
        delete __oldNode;
        return 0;
    }

    if (m_dirty_top_node) {
        delete __oldNode;
        __oldNode = 0;
        m_dirty_top_node = false;
    }

    switch (m_mode)
    {
        case TrackMode:
        case OverlayMode:
        {
            /*MultiTrackPlotter *node = static_cast<MultiTrackPlotter*>(__oldNode);
            if (!node)
                node = new MultiTrackPlotter;

            node->setDataFormat( channel_count, m_availableFrames );
            node->setSize( width(), height() );
            //node->setScaling(m_yZoom);
            node->setOverlay(m_mode == OverlayMode);
            node->setLineWidth(m_lineWidth);

            for( int ch = 0; ch < channel_count; ++ch ) {
                float *channel_data = m_pData + (ch * max_frame_count); //frame vector
                node->setChannelData(ch, channel_data);
            }

            if (m_dirty_colors && m_colors.count())
            {
                int colors_count = m_colors.count();
                for (int ch = 0; ch < channel_count; ++ch) {
                    int color_idx = ch % colors_count;
                    node->setChannelColor( ch, m_colors[color_idx].value<QColor>() );
                }
            }
            return node;*/
        }
        case XYMode:
        {
            XYPlotter *node = static_cast<XYPlotter*>(__oldNode);
            if (!node)
                node = new XYPlotter;

            node->setSize( width(), height() );
            if(m_pTcpClient->time() < m_pageTime)
                node->setLimitsX(m_pageTime, 0.f);
            else
                node->setLimitsX(m_pTcpClient->time(), m_pTcpClient->time() - m_pageTime);

            node->setLimitsY(m_yMax, m_yMin);
            node->setLineWidth(m_lineWidth);

            for(int i = 0; i < MAX_TRACKS; i++)
            {
                if(m_dataLenght  != 0 && m_pxData != NULL && m_pyData != NULL)
                {
                    node->setData( m_pxData,
                                    m_pyData,
                                    m_dataLenght );
                }
             }


            //if (m_dirty_colors && m_colors.count())
            node->setColor("red");//(m_colors[0].value<QColor>() );
            return node;
        }
        default:
            return __oldNode;
        }
    return __oldNode;
}


void Plot2D::geometryChanged(const QRectF & __newGeometry, const QRectF & __oldGeometry)
{
    m_transform.setSize( width(), height() );
    QQuickItem::geometryChanged( __newGeometry, __oldGeometry);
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
    m_stippleEn(false)
{
    setFlag( QQuickItem::ItemHasContents, true );
    m_dirty_top_node = true;
    m_dirty_colors = true;
}

PlotGrid2D::~PlotGrid2D()
{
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

void PlotGrid2D::setXmax(qreal __max)
{
    if(__max == m_xMax)
        return;
    m_xMax = __max;
    emit limitsChanged();
    update();
}

void PlotGrid2D::setXmin(qreal __min)
{
    if(__min == m_xMin)
        return;
    m_xMin = __min;
    emit limitsChanged();
    update();
}

void PlotGrid2D::setYmax(qreal __max)
{
    if(__max == m_yMax)
        return;
    m_yMax = __max;
    emit limitsChanged();
    update();
}

void PlotGrid2D::setYmin(qreal __min)
{
    if(__min == m_xMin)
        return;
    m_xMin = __min;
    emit limitsChanged();
    update();
}

void PlotGrid2D::setLineWidth(qreal __lWidth)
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

QSGNode * PlotGrid2D::updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData *)
 {
     if (m_dirty_top_node) {
         delete __oldNode;
         __oldNode = 0;
         m_dirty_top_node = false;
     }

     XYGridPlotter *node = static_cast<XYGridPlotter*>(__oldNode);
     if (!node)
         node = new XYGridPlotter;

     node->setSize( width(), height() );
     node->setLimitsX(m_xMax, m_xMin);
     node->setLimitsY(m_yMax, m_yMin);
     node->setColor(m_lineColor);
     node->setLineWidth(m_lineWidth);
     node->setGridNumXlines(m_numXlines);
     node->setGridNumYlines(m_numYlines);
     node->stippleEnable(m_stippleEn, m_stippleFactor);
     m_dirty_colors = false;

     return node;
 }

//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
PlotSubGrid2D::PlotSubGrid2D( QQuickItem * __pParent) :
    PlotGrid2D(__pParent),
    m_numXsubLines(1),
    m_numYsubLines(2)
{

}

PlotSubGrid2D::~PlotSubGrid2D()
{
}

void PlotSubGrid2D::setNumXsubLines(int __numLines)
{
    if(__numLines == m_numXsubLines)
        return;
    emit appearanceChanged();
    m_numXsubLines = __numLines;
    update();
}

void PlotSubGrid2D::setNumYsubLines(int __numLines)
{
    if(__numLines == m_numYsubLines)
        return;
    emit appearanceChanged();
    m_numYsubLines = __numLines;
    update();
}

QSGNode * PlotSubGrid2D::updatePaintNode(QSGNode * __oldNode, UpdatePaintNodeData *)
 {
     if (m_dirty_top_node) {
         delete __oldNode;
         __oldNode = 0;
         m_dirty_top_node = false;
     }

     XYSubGridPlotter *node = static_cast<XYSubGridPlotter*>(__oldNode);
     if (!node)
         node = new XYSubGridPlotter;

     node->setSize( width(), height() );
     node->setLimitsX(m_xMax, m_xMin);
     node->setLimitsY(m_yMax, m_yMin);
     node->setColor(m_lineColor);
     node->setLineWidth(m_lineWidth);
     node->setGridNumXlines(m_numXlines);
     node->setGridNumYlines(m_numYlines);
     node->setSubGridNumXlines(m_numXsubLines);
     node->setSubGridNumYlines(m_numYsubLines);
     node->stippleEnable(m_stippleEn, m_stippleFactor);
     m_dirty_colors = false;

     return node;
 }












