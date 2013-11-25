#ifndef SAMPLEDSIGNALS_H
#define SAMPLEDSIGNALS_H

#include <QObject>
#include "Vect.h"

class SampledSignal: public QObject
{
    Q_OBJECT

public:
    explicit SampledSignal(QObject *__pParent = 0);
    ~SampledSignal(){}

    int dataLenght(){return m_xData.vect.count();}
    const float* xData(){return m_xData.vect.data();}
    const float* yData(){return m_yData.vect.data();}

    float frq(){return m_frq;}
    float period(){return m_period;}
    float time(){return m_time;}

    bool maxNumOfSamplesIsLimited(){return m_maxNumOfSamplesIsLimited;}
    int maxNumOfSamles(){return m_maxNumOfSamples;}

    void getLastMsec(float &__msec, float *__pxData, float *__pyData, int &__count);
    void getFromToMsec(float &__msecStart, float &__msecEnd, float *__pxData, float *__pyData, int &__count);
    void getLastNSamples(int &__n, float *__pxData, float *__pyData);

    void setMaxNumOfSamplesIsLimited(bool __isLimit){m_maxNumOfSamplesIsLimited = __isLimit;}
    void setMaxNumOfSamles(int __max);

    virtual void appendY(float *__pyData, int __count);

public slots:
    void clear(){m_xData.vect.clear(); m_yData.vect.clear(); m_time = 0;}
    void setFrq(float __frq);
    void setPeriod(float __period);

protected:
    FloatVect m_xData;
    FloatVect m_yData;
    float m_frq;
    float m_period;
    float m_time;
    bool m_maxNumOfSamplesIsLimited;
    int m_maxNumOfSamples;
};

#endif // SAMPLEDSIGNALS_H
