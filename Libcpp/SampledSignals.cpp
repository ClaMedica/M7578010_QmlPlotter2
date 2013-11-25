#include "SampledSignals.h"

SampledSignal::SampledSignal(QObject *__pParent):
    QObject(__pParent),
    m_frq(1),
    m_period(1),
    m_time(0),
    m_maxNumOfSamplesIsLimited(true),
    m_maxNumOfSamples(10000)

{
    m_xData.vect.reserve(m_maxNumOfSamples);
    m_yData.vect.reserve(m_maxNumOfSamples);
}

void SampledSignal::getLastMsec(float &__msec, float *__pxData, float *__pyData, int &__count)
{
    __count = __msec*m_frq;

    if(__count > dataLenght())
    {
        __count = dataLenght();
        __msec = __count*m_period;
    }
    __pxData = &(m_xData.vect.data()[dataLenght() - __count]);
    __pyData = &(m_yData.vect.data()[dataLenght() - __count]);
}

void SampledSignal::getFromToMsec(float &__msecStart, float &__msecEnd,  float *__pxData, float *__pyData, int &__count)
{
    int countStart, countEnd;

    if(__msecStart < 0.f)
       __msecStart = 0.f;
    if(__msecStart > __msecEnd)
        __msecEnd = __msecStart;

    countStart = __msecStart*m_frq;
    countEnd = __msecEnd*m_frq;

    if(countStart > dataLenght())
    {
        countStart = dataLenght();
        __msecStart = countEnd*m_period;
    }
    if(countEnd > dataLenght())
    {
        countEnd = dataLenght();
        __msecEnd = countEnd*m_period;
    }

    __count = countEnd - countStart;

    __pxData = &m_xData.vect.data()[dataLenght() - __count];
    __pyData = &m_yData.vect.data()[dataLenght() - __count];
}

void SampledSignal::getLastNSamples(int &__n, float *__pxData, float *__pyData)
{
    if(__n > dataLenght())
        __n = dataLenght();

    __pxData = &m_xData.vect.data()[dataLenght() - __n];
    __pyData = &m_yData.vect.data()[dataLenght() - __n];
}

void SampledSignal::setFrq(float __frq)
{
    if(__frq != m_frq)
    {
        m_frq = __frq;
        m_period = 1.f/m_frq;
    }
}

void SampledSignal::setPeriod(float __period)
{
    if(__period != m_period)
    {
        m_period = __period;
        m_frq = 1.f/m_period;
    }
}

void SampledSignal::setMaxNumOfSamles(int __max)
{
    if(__max != m_maxNumOfSamples)
    {
        m_maxNumOfSamples = __max;
        m_xData.vect.reserve(m_maxNumOfSamples);
        m_yData.vect.reserve(m_maxNumOfSamples);
    }
}

void SampledSignal::appendY(float *__pyData, int __count)
{
    if(m_maxNumOfSamplesIsLimited)
    {
        if(dataLenght() + __count >= m_maxNumOfSamples)
        {
            m_yData.vect.remove(0, __count);
            m_xData.vect.remove(0, __count);
        }
    }

    for (int i = 0; i < __count; i++)
    {
        m_yData.vect.append(__pyData[i]);
        m_xData.vect.append(m_time);
        m_time+=m_period;
    }
}


























