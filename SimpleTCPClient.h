#ifndef SIMPLETCPCLIENT_H
#define SIMPLETCPCLIENT_H

#include <QObject>
#include <QtNetwork>

class SimpleTCPClient : public QObject
{
    Q_OBJECT
public:
    explicit SimpleTCPClient(QHostAddress __address = QHostAddress::LocalHost, int __currentPort = 100);
    ~SimpleTCPClient();

    void setHostAddress(QHostAddress __address);
    void setHostPort(int __port);
    void connectToHost();
    void connectToHost(QHostAddress __address, int __port);
    void disconnectToHost();

    QTcpSocket::SocketState getSocketState(){return m_channelTcpSocket->state();}
    QTcpSocket::SocketError getSocketError(){return m_channelTcpSocket->error();}
    bool socketInUsed(){return m_channelInUse;}

signals:
    void connectedToHost();
    void diconnectedFromHost();
    void dataReady();

public slots:

protected slots:
    virtual void onDataReady(){emit dataReady();}

protected:

private:
    //single socket of interest
    QTcpSocket *m_channelTcpSocket;

    QHostAddress m_hostAddress;
    int m_hostPort;
    bool m_channelInUse;
};

#endif // SIMPLETCPCLIENT_H
