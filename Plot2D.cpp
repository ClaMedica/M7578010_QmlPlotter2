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
    m_srvPort(-1),
    m_scopeIndex(-1),
    m_running(false),
    m_pData(0),
    m_availableFrames(0),
    m_xOffset( 0.f ),
    m_yOffset( 0.f ),
    m_xZoom( 1.f ),
    m_yZoom( 1.f ),
    m_mode( TrackMode ),
    m_lineWidth(1.f)
{
    setFlag( QQuickItem::ItemHasContents, true );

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

    m_srvPort = __port;
}

void Plot2D::setBufferNumber( int __n )
{
    if( m_running ) {
        // TODO: release used reader?
        //initScopeReader( m_shm, n );
    }
    m_scopeIndex = __n;
}

int Plot2D::updateInterval() const {
    return m_pTimer->interval();
}

void Plot2D::setUpdateInterval( int interval ) {
    m_pTimer->setInterval( qMax(0, interval) );
}

void Plot2D::start()
{
    if( m_running ) return;
    if( m_srvPort < 0 || m_scopeIndex < 0 ) return;

    connectSharedMemory( m_srvPort );
    if( 0/*!m_shm->client*/ ) {
        stop();
        return;
    }

    //initScopeReader( m_shm, m_scopeIndex );

    m_pTimer->start();

    m_running = true;

    emit runningChanged(m_running);
}

void Plot2D::stop()
{
    // TODO: release used reader?

    //delete m_shm->client;
    //m_shm->client = 0;

    m_pTimer->stop();

    m_running = false;

    emit runningChanged(m_running);
}

void Plot2D::pullData()
{
    //bool valid = m_shm->reader.valid();
    //qcDebugMsg(1, tr("valid = %1").arg(valid));
    //if(!valid) return;

    //bool ok = m_shm->reader.pull( _availableFrames );
    //qcDebugMsg(1, tr("Got %1 frames").arg(_availableFrames) );
    //if(ok) {
        //_data = m_shm->reader.data();
        update();
    //}
}

QSGNode * Plot2D::updatePaintNode(QSGNode * __oldNode,
                                         UpdatePaintNodeData *)
{
    if (!m_running || m_availableFrames < 1) {
        delete __oldNode;
        return 0;
    }

    int channel_count = 1;//m_shm->reader.channels();
    int max_frame_count = 1;//m_shm->reader.max_frames();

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
            MultiTrackPlotter *node = static_cast<MultiTrackPlotter*>(__oldNode);
            if (!node)
                node = new MultiTrackPlotter;

            node->setDataFormat( channel_count, m_availableFrames );
            node->setSize( width(), height() );
            node->setScaling(m_yZoom);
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

            return node;
        }
        case XYMode:
        {
            XYPlotter *node = static_cast<XYPlotter*>(__oldNode);
            if (!node)
                node = new XYPlotter;

            node->setSize( width(), height() );
            node->setScaling(m_xZoom, m_yZoom);
            node->setLineWidth(m_lineWidth);

            if ( channel_count >= 2)
            {
                node->setData( m_pData,
                               m_pData + max_frame_count,
                               m_availableFrames );
            }

            if (m_dirty_colors && m_colors.count())
                node->setColor( m_colors[0].value<QColor>() );

            return node;
        }
        default:
            return __oldNode;
        }
}

void Plot2D::connectSharedMemory( int __port )
{
    try {
        //server_shared_memory_client * client = new server_shared_memory_client(port);
        //m_shm->client = client;
        qDebug("Plot2D: Shared memory connected");
    } catch (std::exception & e) {
        //m_shm->client = 0;
        qWarning() << "Plot2D: Cannot connect to shared memory:" << e.what();
    }
}

void Plot2D::initScopeReader( /*Plot2DShm *__shm,*/ int __index )
{
    //shm->reader = shm->client->get_scope_buffer_reader( index );
    qDebug() << "Plot2D: Initialized scope buffer reader for index:" << __index;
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
    update();
}

void PlotGrid2D::setNumYlines(int __numLines)
{
    if(__numLines == m_numYlines)
        return;
    m_numYlines = __numLines;
    update();
}

void PlotGrid2D::setXmax(qreal __max)
{
    if(__max == m_xMax)
        return;
    m_xMax = __max;
    update();
}

void PlotGrid2D::setXmin(qreal __min)
{
    if(__min == m_xMin)
        return;
    m_xMin = __min;
    update();
}

void PlotGrid2D::setYmax(qreal __max)
{
    if(__max == m_yMax)
        return;
    m_yMax = __max;
    update();
}

void PlotGrid2D::setYmin(qreal __min)
{
    if(__min == m_xMin)
        return;
    m_xMin = __min;
    update();
}

void PlotGrid2D::setLineWidth(qreal __lWidth)
{
    if(__lWidth == m_lineWidth)
        return;
    m_lineWidth = __lWidth;
    update();
}

void PlotGrid2D::setLineColor(QColor __color)
{
    if(__color == m_lineColor)
        return;
    m_lineColor = __color;
    update();
}

void PlotGrid2D::setStippleEn(bool __en)
{
    if(__en == m_stippleEn)
        return;
    m_stippleEn = __en;
    update();
}

void PlotGrid2D::setStippleFactor(uint __factor)
{
    if(__factor == m_stippleFactor)
        return;
    m_stippleFactor = __factor;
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
    m_numXsubLines = __numLines;
    update();
}

void PlotSubGrid2D::setNumYsubLines(int __numLines)
{
    if(__numLines == m_numYsubLines)
        return;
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












