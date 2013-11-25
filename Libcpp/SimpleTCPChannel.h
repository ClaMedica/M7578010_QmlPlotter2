/**
 * This module defines a very simple TCP channel, with the follwing features:
 *  - it accepts a single active connection on the port it's listening on.
 *  - it gives basic functions to read and write binary data
 */

#ifndef SIMPLETCPCHANNEL_H
#define SIMPLETCPCHANNEL_H

#include <QtNetwork>

class SimpleTCPChannel : public QObject{
    Q_OBJECT
private:
    //// information for channel - BEGIN ////

    //tcp server
    QTcpServer *m_channelTcpServer;

    //single socket of interest
    QTcpSocket *m_channelTcpSocket;

    //flag to check whether socket of current channel is in use or not.
    // This is used to ignore incoming connection occurred when channel is
    // already in use
    bool m_channelInUse;

    QHostAddress m_address;
    int m_port;
    //// information for channel - END////

public slots:
    /**
     * Slot to manage incoming connection
     */
    void manageIncomingConnection();

    /**
     * Slot invoked for disconnection of client on channel -> it sets corresponding
     * bool status properly
     */
    void managechannelOneDisconnection();

public:
    /**
     * Basic constructor. It sets TCP server to be listening on currentPort.
     */
    SimpleTCPChannel(QHostAddress __address = QHostAddress::LocalHost, int __currentPort = 2000);

    ~SimpleTCPChannel();

    /**
     * It sends given data on socket.
     * Length of message is copied at the top of the message, using a qint32 variable.
     *
     * @param msg   data to be sent
     * @param len   length of message.
     */
    void sendData(char* __pMsg, quint32 __len);

    /**
     * it returns TCP-server object used for current channel
     */
    QTcpServer* getQTcpServer();

    /**
     * it returns TCP-socket object used for current channel
     */
    QTcpSocket* getQTcpSocket();

    QHostAddress serverAddress(){return m_address;}
    int serverPort(){return m_port;}

    void listen();

signals:

    /**
     * This signal indicates that a client has connectected to current TCP server, and so a TCP socket
     * is available
     */
    void signal_clientConnected();

    /**
     * This signal indicates that client has connectected from current TCP socket
     */
    void signal_clientDisconnected();
};

#endif // SIMPLESERVER_H
