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

#include "Oscilloscope.h"

#include <QSGGeometryNode>
#include <QSGTransformNode>
#include <QSGFlatColorMaterial>
#include <QDebug>

Oscilloscope::Oscilloscope( QQuickItem * __pParent) :
    QQuickItem(__pParent),
    m_srvPort(-1),
    m_scopeIndex(-1),
    //m_shm(new OscilloscopeShm(this)),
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

Oscilloscope::~Oscilloscope()
{
    stop();
}

void Oscilloscope::setServerPort( int __port )
{
    if( m_running ) {
        qWarning( "Oscilloscope: Can not change server port while running!" );
        return;
    }

    m_srvPort = __port;
}

void Oscilloscope::setBufferNumber( int __n )
{
    if( m_running ) {
        // TODO: release used reader?
        //initScopeReader( m_shm, n );
    }
    m_scopeIndex = __n;
}

int Oscilloscope::updateInterval() const {
    return m_pTimer->interval();
}

void Oscilloscope::setUpdateInterval( int interval ) {
    m_pTimer->setInterval( qMax(0, interval) );
}

void Oscilloscope::start()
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

void Oscilloscope::stop()
{
    // TODO: release used reader?

    //delete m_shm->client;
    //m_shm->client = 0;

    m_pTimer->stop();

    m_running = false;

    emit runningChanged(m_running);
}

void Oscilloscope::pullData()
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

QSGNode * Oscilloscope::updatePaintNode(QSGNode * __oldNode,
                                         UpdatePaintNodeData *)
{
    if (!m_running || m_availableFrames < 2) {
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

void Oscilloscope::connectSharedMemory( int __port )
{
    try {
        //server_shared_memory_client * client = new server_shared_memory_client(port);
        //m_shm->client = client;
        qDebug("Oscilloscope: Shared memory connected");
    } catch (std::exception & e) {
        //m_shm->client = 0;
        qWarning() << "Oscilloscope: Cannot connect to shared memory:" << e.what();
    }
}

void Oscilloscope::initScopeReader( OscilloscopeShm *__shm, int __index )
{
    //shm->reader = shm->client->get_scope_buffer_reader( index );
    qDebug() << "Oscilloscope: Initialized scope buffer reader for index:" << __index;
}

MultiTrackPlotter::MultiTrackPlotter():
    m_frame_count(0),
    m_channel_count(0),
    m_overlay(false),
    m_scaling(1.0),
    m_width(1.0),
    m_height(1.0)
{}

void MultiTrackPlotter::setDataFormat( int __channels, int __frames )
{
    if (__channels == m_channel_count && __frames == m_frame_count)
        return;

    m_frame_count = __frames;

    if (__channels != m_channel_count)
    {
        m_channel_count = __channels;

        removeAllChildNodes();

        for (int idx = 0; idx < m_channel_count; ++idx)
        {
            PlotNode1D *pPlotNode = new PlotNode1D;
            QSGTransformNode *pTransformNode = new QSGTransformNode;
            pTransformNode->appendChildNode(pPlotNode);
            this->appendChildNode(pTransformNode);
        }
    }

    updateTransform();
}

void MultiTrackPlotter::setChannelData( int __channel, float *__pData )
{
    Q_ASSERT(__channel >= 0 && __channel < m_channel_count);

    QSGNode *transformNode = childAtIndex(__channel);
    PlotNode1D *plotNode = static_cast<PlotNode1D*>( transformNode->childAtIndex(0) );
    plotNode->setData(__pData, m_frame_count);
}

void MultiTrackPlotter::setOverlay( bool __overlay )
{
    if (m_overlay == __overlay)
        return;
    m_overlay = __overlay;
    updateTransform();
}

void MultiTrackPlotter::setSize( qreal __width, qreal __height )
{
    if (__width == m_width && __height == m_height)
        return;
    m_width = __width;
    m_height = __height;
    updateTransform();
}

void MultiTrackPlotter::setScaling( qreal __scaling )
{
    if (__scaling == m_scaling)
        return;
    m_scaling = __scaling;
    updateTransform();
}

void MultiTrackPlotter::setColor( const QColor & __color )
{
    for (int idx = 0; idx < m_channel_count; ++idx)
    {
        setChannelColor(idx, __color);
    }
}

void MultiTrackPlotter::setChannelColor( int __channel, const QColor & __color )
{
    QSGNode *transformNode = childAtIndex(__channel);
    PlotNode1D *plotNode = static_cast<PlotNode1D*>( transformNode->childAtIndex(0) );
    plotNode->setColor(__color);
}

void MultiTrackPlotter::setLineWidth( float __width )
{
    for (int idx = 0; idx < m_channel_count; ++idx)
    {
        setChannelLineWidth(idx, __width);
    }
}

void MultiTrackPlotter::setChannelLineWidth(int __channel, float __width)
{
    QSGNode *transformNode = childAtIndex(__channel);
    PlotNode1D *plotNode = static_cast<PlotNode1D*>( transformNode->childAtIndex(0) );
    plotNode->setLineWidth(__width);
}

void MultiTrackPlotter::updateTransform()
{
    qreal y_scaling = 1.0;
    y_scaling *= m_height * 0.5;
    if (!m_overlay && m_channel_count > 1)
        y_scaling /= m_channel_count;

    qreal x_scaling = m_width;
    if (m_frame_count > 1)
        x_scaling /= (m_frame_count - 1);

    for (int idx = 0; idx < m_channel_count; ++idx)
    {
        qreal y_translation = 1.0;
        if (!m_overlay)
            y_translation += idx * 2.0;

        QMatrix4x4 matrix;
        matrix.scale(x_scaling, y_scaling);
        matrix.translate(0.0, y_translation);
        matrix.scale(1.0, -m_scaling); // flip y axis!

        QSGTransformNode *transformNode = static_cast<QSGTransformNode*>( childAtIndex(idx) );;
        transformNode->setMatrix(matrix);
    }
}

XYPlotter::XYPlotter():
    m_width(1.0),
    m_height(1.0),
    m_xScaling(1.0),
    m_yScaling(1.0)
{
    m_geom_node = new PlotNode2D;
    appendChildNode( m_geom_node );
}

void XYPlotter::setSize( qreal __width, qreal __height )
{
    if (__width == m_width && __height == m_height)
        return;
    m_width = __width;
    m_height = __height;
    updateTransform();
}

void XYPlotter::setScaling( qreal __xScaling, qreal __yScaling )
{
    if(m_xScaling == __xScaling && m_yScaling == __yScaling)
        return;
    m_xScaling = __xScaling;
    m_yScaling = __yScaling;
    updateTransform();
}

void XYPlotter::setColor( const QColor & __color )
{
    m_geom_node->setColor(__color);
}

void XYPlotter::setData( float * __pxData, float * __pyData, int __count )
{
    m_geom_node->setData(__pxData, __pyData, __count);
}

void XYPlotter::setLineWidth(float __width)
{
    m_geom_node->setLineWidth(__width);
}

void XYPlotter::updateTransform()
{
    qreal size_scale = qMin(m_width, m_height);

    QMatrix4x4 matrix;
    matrix.translate(m_width * 0.5,
                     m_height * 0.5);
    matrix.scale(0.5 * size_scale * m_xScaling,
                 -0.5 * size_scale * m_yScaling); // flip y axis!
    setMatrix(matrix);
}

PlotNode1D::PlotNode1D():
    m_geometry(QSGGeometry::defaultAttributes_Point2D(), 0),
    m_lineWidth(1)
{
    m_geometry.setDrawingMode(GL_LINE_STRIP);
    m_geometry.setLineWidth(m_lineWidth);
    //m_geometry.setVertexDataPattern(QSGGeometry::DynamicPattern);

    setGeometry(&m_geometry);
    setMaterial(&m_material);
}

void PlotNode1D::setData( float * __pData, int __count )
{
    if (m_geometry.vertexCount() != __count)
        m_geometry.allocate(__count);

    QSGGeometry::Point2D *pVertices = m_geometry.vertexDataAsPoint2D();

    for (int idx = 0; idx < __count; ++idx)
        pVertices[idx].set( (float) idx, __pData[idx] );

    markDirty(QSGNode::DirtyGeometry);
}

void PlotNode1D::setColor( const QColor & __color )
{
    m_material.setColor(__color);
    markDirty(QSGNode::DirtyMaterial);
}

void  PlotNode1D::setLineWidth(float __width)
{
    if(__width <= 0)
        __width = 1;
    if ( m_lineWidth != __width)
    {
        m_lineWidth = __width;
        m_geometry.setLineWidth(m_lineWidth);
        markDirty(QSGNode::DirtyGeometry);
    }
}

PlotNode2D::PlotNode2D():
    m_geometry(QSGGeometry::defaultAttributes_Point2D(), 0),
    m_lineWidth(1)
{
    m_geometry.setDrawingMode(GL_LINE_STRIP);
    m_geometry.setLineWidth(m_lineWidth);
    //m_geometry.setVertexDataPattern(QSGGeometry::DynamicPattern);

    setGeometry(&m_geometry);
    setMaterial(&m_material);
}

void PlotNode2D::setData( float * __pxData, float * __pyData, int __count )
{
    if (m_geometry.vertexCount() != __count)
        m_geometry.allocate(__count);

    QSGGeometry::Point2D *vertices = m_geometry.vertexDataAsPoint2D();

    for (int idx = 0; idx < __count; ++idx)
        vertices[idx].set( __pxData[idx], __pyData[idx] );

    markDirty(QSGNode::DirtyGeometry);
}

void PlotNode2D::setColor( const QColor & __color )
{
    m_material.setColor(__color);
    markDirty(QSGNode::DirtyMaterial);
}

void  PlotNode2D::setLineWidth(float __width)
{
    if(__width <= 0)
        __width = 1;
    if ( m_lineWidth != __width)
    {
        m_lineWidth = __width;
        m_geometry.setLineWidth(m_lineWidth);
        markDirty(QSGNode::DirtyGeometry);
    }
}



