#include "Plot2DTCPClient.h"


Plot2DTCPClient::Plot2DTCPClient(QHostAddress __address, int __currentPort, int __maxNumChan):
    SimpleTCPClient(__address, __currentPort)
{
    if(__maxNumChan <= 0)
        __maxNumChan = 1;
    m_maxNumChan = __maxNumChan;

    m_pChan  = new SampledSignal * [m_maxNumChan];
    m_pCurrX = new long[m_maxNumChan];
    m_pPrevX = new long[m_maxNumChan];
    m_pTcpRx = new long[m_maxNumChan];
    m_pDataChanSamplesNum = new int[m_maxNumChan];

    for (int i = 0; i < m_maxNumChan; i++)
    {
        m_pChan[i] = new SampledSignal();
        m_pCurrX[i] = 0;
        m_pPrevX[i] = -1;
    }
    m_pTransform = NULL;
}

Plot2DTCPClient::~Plot2DTCPClient()
{
    for (int i = 0; i < m_maxNumChan; i++) {
        delete m_pChan[i];
        m_pChan[i] = NULL;
    }

    delete[] m_pChan;
    m_pChan = NULL;
    delete[] m_pCurrX;
    m_pCurrX = NULL;
    delete[] m_pPrevX;
    m_pPrevX = NULL;
    delete[] m_pDataChanSamplesNum;
    m_pDataChanSamplesNum = NULL;
    delete[] m_pTcpRx;
    m_pTcpRx = NULL;
}

void Plot2DTCPClient::requestData()
{
    int chan = -1;  // 0xFFFFFFFF;
    this->sendData(((char*)(&chan)), (quint32)sizeof(int));
}

/**
 * TCP PACKET:
 * - numChan, type qint32. Number on channel present into the packet. It has to be between 0 and m_maxNumChan
 * The following data are repeated numChan times
 * - currChan, type qint32. Current channel has to be a value between 0 and m_maxNumChan
 * - numChanData, type qint32. Number of samples (float) for the current channel
 * - samples, type qreal, lenght numChanData. Channel's samples
 */
void Plot2DTCPClient:: onDataReady()
{
    QByteArray block;
    block = m_channelTcpSocket->readAll();

    bool samplesToRead = true;
    while(samplesToRead)
    {
        qint32 numChan = 0;
        qint32 numBytes = 0;
        qint32 currChan = 0;
        qint32 numChanData = 0;
        int currPos = 0;

        int inc = 0;
        int tinc = 0;
        qreal sample;
        int i = 0;

        int cntCycles;
        QDataStream in(&block, QIODevice::ReadOnly);

        in >> numBytes;
        //qDebug()<<"N° bytes: "<<numBytes;

        if (numBytes <= 0)
        {
            qWarning("Plot2DTCPClient: invalid packet size %d, dropping buffered data", numBytes);
            block.clear();
            break;
        }

        if(block.size() < numBytes)
            break; 

        currPos += sizeof(qint32);
        //Chan number
        in >> numChan;
        //qDebug()<<"N° chan: "<<numChan;
        currPos += sizeof(qint32);
        if(numChan > m_maxNumChan)
        {
            qWarning( "ERROR, numChan(%d) > m_maxNumChan(%d)", numChan, m_maxNumChan);
            SimpleTCPClient::onDataReady();
            return;
        }

        for(int k = 0; k < numChan; k++)
        {
            in >> currChan;
            currPos += sizeof(qint32);
            in >> numChanData;
            currPos += sizeof(qint32);
            m_pDataChanSamplesNum[k] = numChanData;

            cntCycles = 0;
            if(currChan < m_maxNumChan && currChan >= 0)
            {
                m_pTcpRx[currChan]++;

                // Avoid divisions by zero or dereferencing a missing transform.
                if(m_pTransform == NULL || m_pTransform->xScaling() == 0)
                    inc = 1;
                else
                    inc = m_pChan[currChan]->frq() / m_pTransform->xScaling();
                //qDebug()<<inc<<m_pChan[currChan]->frq()<<m_pTransform->xScaling()<<m_pTransform->width()<<m_pTransform->xMax()<<m_pTransform->xMin();
                if(inc >= numChanData)
                    inc = numChanData;// (float)numChanData/2.0;
                else if (inc > 1)
                {
                    int div = numChanData / inc + 1;
                    inc = (float)numChanData/ (float)div;
                }

                if(inc < 1)
                    inc = 1;

                i = 0;
                while( i < numChanData)
                {//finchè ho campioni nel canale corrente
                    cntCycles++;
                    in >> sample;//pesco un campione

                    if(m_pTransform != NULL)
                    {
                        m_pCurrX[currChan] = m_pChan[currChan]->time() * m_pTransform->xScaling();
                        //qDebug()<<m_pCurrX[currChan]<<m_pPrevX[currChan];
                        if(m_pCurrX[currChan] != m_pPrevX[currChan])
                        {
                            m_pChan[currChan]->appendY(sample);
                            m_pPrevX[currChan] = m_pCurrX[currChan];
                            tinc = inc -1;
                        }
                        else
                        {
                            tinc = inc;
                        }
                    }
                    else
                    {
                        m_pChan[currChan]->appendY(sample);
                        tinc = 0;
                    }
                    i += inc;
                    if(i <= numChanData)
                        currPos += inc * sizeof(qreal);
                    else
                    {
                        currPos = sizeof(qint32)*2;
                        for(int m = 0; m < k+1; m++)
                            currPos += (sizeof(qint32)*2 + m_pDataChanSamplesNum[m]*sizeof(qreal));
                        tinc = numChanData+inc - i - 1;
                    }
                    //qDebug( "Plot2DTCPClient: chan %d, tcp Rx %d, numData %d", currChan,  m_pTcpRx[currChan], numChanData);
                    m_pChan[currChan]->incTime(tinc);
                    if(inc > 1)
                        if(!in.device()->seek(currPos))
                        {
                            qCritical( "seek error currPos (%d) out of range", currPos);
                            break;
                        }
                }
                //qDebug( "Plot2DTCPClient: cycles per chan %d" ,cntCycles);
            }
            else
            {
                qWarning( " packet corrupt --> currChan (%d) out of range", currChan);
            }
        }

        //rimuoviamo roba gia'  processata
        const int packetSize = numBytes + (int)sizeof(qint32);
        if (packetSize <= 0 || packetSize > block.size())
        {
            qWarning("Plot2DTCPClient: packet size out of range (%d), dropping buffered data", packetSize);
            block.clear();
            break;
        }

        block.remove(0, packetSize);

        if (block.size() < 4)
            samplesToRead = false;
    }

    m_time = m_pChan[0]->time();
    SimpleTCPClient::onDataReady();
}













