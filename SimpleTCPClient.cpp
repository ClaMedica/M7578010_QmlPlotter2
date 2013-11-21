#include "SimpleTCPClient.h"

SimpleTCPClient::SimpleTCPClient(QHostAddress __address, int __port) :
    QObject(this)
{
    m_hostAddress = __address;
    m_hostPort = __port;

    m_channelTcpSocket = new QTcpSocket(this);
    m_channelInUse = false;

    connect(m_channelTcpSocket, SIGNAL(readyRead()), this, SLOT(onDataReady()));
}

SimpleTCPClient::~SimpleTCPClient()
{
    if(m_channelInUse)
        m_channelTcpSocket->close();

    delete m_channelTcpSocket;
}

void SimpleTCPClient::setHostAddress(QHostAddress __address)
{
    if(m_channelInUse)
        return;
    m_hostAddress = __address;
}

void SimpleTCPClient::setHostPort(int __port)
{
    if(m_channelInUse)
        return;
}

void SimpleTCPClient::connectToHost()
{
    if(m_channelInUse)
        return;

}

void SimpleTCPClient::connectToHost(QHostAddress __address, int __port)
{
    if(m_channelInUse)
        return;
}

void SimpleTCPClient::disconnectToHost()
{

}








