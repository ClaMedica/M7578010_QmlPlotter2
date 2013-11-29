#include "Plot2DTCPClient.h"

Plot2DTCPClient::Plot2DTCPClient(QHostAddress __address, int __currentPort, int __maxNumChan):
    SimpleTCPClient(__address, __currentPort)
{
    if(__maxNumChan <= 0)
        __maxNumChan = 0;
    m_maxNumChan = __maxNumChan;

    m_pChan = new SampledSignal*[m_maxNumChan];
    for (int i = 0; i < m_maxNumChan; i++)
        m_pChan[i] = new SampledSignal();

    m_pTransform = NULL;
    m_currX = 0;
    m_prevX = -1;

}

Plot2DTCPClient::~Plot2DTCPClient()
{
    for (int i = 0; i < m_maxNumChan; i++)
        delete m_pChan[i];

    delete m_pChan;
}

void Plot2DTCPClient::requestData()
{
    int chan = 0xFFFFFFFF;
    this->sendData(((char*)(&chan)), (quint32)sizeof(int));
}

void Plot2DTCPClient:: onDataReady()
{
    /**
     * TCP PACKET:
     * - numChan, type qint32. Number on channel present into the packet. It has to be between 0 and m_maxNumChan
     * - the following data are repeated numChan times
     * - currChan, type qint32. Current channel has to be a value between 0 and m_maxNumChan
     * - numChanData, type qint32. Number of samples (float) for the current channel
     * - samplles, thype float, lenght numChanData. Channel's samples
     */
    QByteArray block;
    QDataStream in(&block, QIODevice::ReadOnly);
    block = m_channelTcpSocket->readAll();
    qint32 numChan;
    qint32 numBytes;
    qint32 currChan;
    qint32 numChanData;
    float sample;
    int i, inc;
    int currPos = 0;
    in >> numBytes;
    currPos +=sizeof(qint32);
    //Chan number
    in >> numChan;
    currPos +=sizeof(qint32);
    if(numChan > m_maxNumChan)
    {
        numChan = m_maxNumChan;
        qDebug( "Plot2DTCPClient: WARNING, numChan(%d) > m_maxNumChan(%d) --> forced numChan = m_maxNumChan", numChan, m_maxNumChan);
    }

    for(int k = 0; k < numChan; k++)
    {
        in >> currChan;
        currPos +=sizeof(qint32);
        in >> numChanData;
        currPos +=sizeof(qint32);
        if(currChan < m_maxNumChan)
        {
            i = 0;
            if(m_pTransform != NULL)
            {
                inc = (1.f/m_pTransform->xScaling())*m_pChan[currChan]->frq();
                inc--;
                if(inc > numChanData)
                    inc = numChanData/2;
                else
                    inc -= inc % numChanData;
                if(inc <= 0) inc = 1;
                inc = 1;
            }else
            {
               inc = 1;
            }
            while( i < numChanData)
            {
                in >> sample;
                currPos +=sizeof(float);
                if(m_pTransform != NULL)
                {
                    m_currX = m_pChan[currChan]->time()*m_pTransform->xScaling();
                    if(m_currX != m_prevX)
                    {
                        m_pChan[currChan]->appendY(sample);
                        m_pChan[currChan]->incTime(inc-1);
                    }else
                        m_pChan[currChan]->incTime(inc);
                    m_prevX = m_currX;
                }else
                {
                    m_pChan[currChan]->appendY(sample);
                }
                i += inc;
                if(inc-1 > 0)
                {
                    currPos +=(inc-1)*sizeof(float);
                    in.device()->seek(currPos);
                }
            }
        }
        else
        {
            qDebug( "Plot2DTCPClient: WARNING, packet corrupt --> currChan (%d) out of range", currChan);
        }
    }


    m_time = m_pChan[0]->time();
    SimpleTCPClient::onDataReady();
}













