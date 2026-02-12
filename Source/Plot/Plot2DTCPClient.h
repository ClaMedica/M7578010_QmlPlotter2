#ifndef PLOT2DTCPCLIENT_H
#define PLOT2DTCPCLIENT_H

#include "../Source/Libcpp/SimpleTCPClient.h"
#include "../Source/Libcpp/SampledSignals.h"
#include "PlotTransforms.h"

class Plot2DTCPClient : public SimpleTCPClient
{
    Q_OBJECT

public:
    Plot2DTCPClient(QHostAddress __address = QHostAddress::LocalHost, int __currentPort = 2000, int __maxNumChan = 1);
    ~Plot2DTCPClient();

    SampledSignal *sampledSignal(int __chan){if(__chan >= m_maxNumChan) return NULL; return m_pChan[__chan];}
    int maxNumChan(){return m_maxNumChan;}

    void setTransform(Plot2DBaseTransformNode *__pTransform){m_pTransform = __pTransform;
                                                            for(int i = 0; i < m_maxNumChan; i++)
                                                                {m_pCurrX[i] = 0; m_pPrevX[i] = -1;}}

    void requestData();

    void setTime(double timeValue) {m_time = timeValue;}
    double time(){return m_time;}

protected slots:
    virtual void onDataReady();

protected:
    SampledSignal **m_pChan;
    int m_maxNumChan;
    int *m_pDataChanSamplesNum;
    Plot2DBaseTransformNode *m_pTransform;
    long *m_pCurrX;
    long *m_pPrevX;
    double m_time;
    long *m_pTcpRx;

};

#endif // PLOT2DTCPCLIENT_H
