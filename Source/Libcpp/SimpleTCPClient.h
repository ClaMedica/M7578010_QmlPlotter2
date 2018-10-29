#ifndef SIMPLETCPCLIENT_H
#define SIMPLETCPCLIENT_H

#include <QObject>
#include <QtNetwork>

class SimpleTCPClient : public QObject
{
    Q_OBJECT

public:
    explicit SimpleTCPClient(QHostAddress __address = QHostAddress::LocalHost, int __currentPort = 2000);
    ~SimpleTCPClient();

    QHostAddress hostAddress(){return m_hostAddress;}
    int hostPort(){return m_hostPort;}

    void sendData(char* msg, quint32 len);
    bool setHostAddress(QHostAddress __address);
    bool setHostPort(int __port);
    bool connectToHost();
    bool connectToHost(QHostAddress __address, int __port);
    bool waitForConnected(int __timeout = 30000){return m_channelTcpSocket->waitForConnected(__timeout);}
    bool disconnectToHost();
    bool waitForDisconnected(int __timeout = 30000){
        if(m_channelTcpSocket->state() == QAbstractSocket::UnconnectedState)
            return true;
        return m_channelTcpSocket->waitForDisconnected(__timeout);}

    QTcpSocket::SocketState getSocketState(){return m_channelTcpSocket->state();}
    QTcpSocket::SocketError getSocketError(){return m_channelTcpSocket->error();}
    bool socketInUsed(){return m_channelInUse;}

signals:
    void connectedToHost();
    void disconnectFromHost();
    void dataReady();
    void tcpError(QAbstractSocket::SocketError);

public slots:

protected slots:
    virtual void onDataReady(){}//emit dataReady();}
    virtual void onTcpError(QAbstractSocket::SocketError);
    virtual void onConnectedToHost();
    virtual void onDisconnectedFromHost();

protected:
    //single socket of interest
    QTcpSocket *m_channelTcpSocket;

    QHostAddress m_hostAddress;
    int m_hostPort;
    bool m_channelInUse;
};

#endif // SIMPLETCPCLIENT_H
