#ifndef PLOT2DTCPCLIENT_H
#define PLOT2DTCPCLIENT_H

#include "SimpleTCPClient.h"
#include "SampledSignals.h"
#include "PlotTransforms.h"

class Plot2DTCPClient : public SimpleTCPClient
{
    Q_OBJECT

public:
    Plot2DTCPClient(QHostAddress __address = QHostAddress::LocalHost, int __currentPort = 2000, int __maxNumChan = 1);
    ~Plot2DTCPClient();

    SampledSignal *sampledSignal(int __chan){if(__chan > m_maxNumChan) return NULL; return m_pChan[__chan];}
    int maxNumChan(){return m_maxNumChan;}

    void setTransform(Plot2DBaseTransformNode *__pTransform){m_pTransform = __pTransform; m_currX = 0; m_prevX = -1;}

    void requestData();

    float time(){return m_time;}

protected slots:
    virtual void onDataReady();

protected:
    SampledSignal **m_pChan;
    int m_maxNumChan;
    Plot2DBaseTransformNode *m_pTransform;
    long m_currX;
    long m_prevX;
    float m_time;

};

#endif // PLOT2DTCPCLIENT_H
