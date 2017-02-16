#include "SampledSignals.h"

template <class T>
SampledSignalTBufferT<T>::SampledSignalTBufferT(int __size, int __shift)
{
    if(__size == 0)
    {
        m_pData = NULL;
        m_size = 0;
        m_cnt = 0;
        m_shiftBack = 0;
    }
    else
    {
        if(__size < 100)
            __size = 100;
        if(__shift > __size)
            __shift = __size * 0.25;
        m_shiftBack = __shift;
        reserve(__size);
    }
}

template <class T>
SampledSignalTBufferT<T>::~SampledSignalTBufferT()
{
    destroy();
}

template <class T>
T *SampledSignalTBufferT<T>::data()
{
    return &m_pData[0];
}

template <class T>
void SampledSignalTBufferT<T>::reserve(int __size)
{
    if(m_pData != NULL)
        destroy();
    alloc(__size);
}

template <class T>
void SampledSignalTBufferT<T>::remove(int __start, int __count)
{
    if(m_pData == NULL)
        return;

    if(__start < 0)
        __start = 0;
    if(__start > m_cnt)
        __start = m_cnt;
    if(__count <= 0)
        return;
    if (__count > m_cnt)
        __count = m_cnt;

    if((__start + __count) >= m_cnt)
    {
        clear();
        return;
    }

    memcpy(&m_pData[__start], &m_pData[__start+__count], (m_cnt - __count - __start)*sizeof(T));
    m_cnt -= __count;
}

template <class T>
void SampledSignalTBufferT<T>::append(T *__pData, int __count)
{
    if(m_pData == NULL)
        return;
    if((m_cnt + __count) > m_size)
        remove(0, m_size - m_shiftBack - __count);

    memcpy(m_pData[m_cnt], __pData, __count * sizeof(T));
    m_cnt += __count;
}

template <class T>
void SampledSignalTBufferT<T>::append(T __data)
{
    if(m_pData == NULL)
        return;

    if(m_cnt + 1 > m_size)
         remove(0, m_size - m_shiftBack - 1);

    m_pData[m_cnt++] = __data;
}

template <class T>
void SampledSignalTBufferT<T>::clear()
{
   m_cnt = 0;
}

template <class T>
void SampledSignalTBufferT<T>::alloc(int __size)
{
    if(m_pData != NULL || __size <= 0)
        return;

    m_pData = new T[__size];

    if( m_pData != NULL )
        m_size = __size;		// buffer size paddato
    else
        m_size = 0; 			// buffer size annullato

    m_shiftBack = __size *0.25;
}

template <class T>
void SampledSignalTBufferT<T>::destroy()
{
    if(m_pData == NULL)
        return;

    delete m_pData;
    m_pData = NULL;
    m_size = 0;
    m_shiftBack = 0;
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
template <class T>
SampledSignalT<T>::SampledSignalT():
    m_frq(1),
    m_period(1),
    m_time(0),
    m_maxNumOfSamplesIsLimited(true),
    m_maxNumOfSamples(10000)

{
    m_xData.reserve(m_maxNumOfSamples);
    m_yData.reserve(m_maxNumOfSamples);
}

template <class T>
void SampledSignalT<T>::getLastMsec(double &__msec, T *&__pxData, T *&__pyData, int &__count)
{
    __count = __msec*m_frq;
    if(__count > dataLenght())
    {
        __count = dataLenght();
        __msec = __count*m_period;
    }
    __pxData = & m_xData.data()[dataLenght() - __count];
    __pyData = & m_yData.data()[dataLenght() - __count];
}

template <class T>
void SampledSignalT<T>::getFromToMsec(double &__msecStart, double &__msecEnd,  T *&__pxData, T *&__pyData, int &__count)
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

    __pxData = &m_xData.data()[dataLenght() - __count];
    __pyData = &m_yData.data()[dataLenght() - __count];
}

template <class T>
void SampledSignalT<T>::getLastNSamples(int &__n, T *&__pxData, T *&__pyData)
{
    if(__n > dataLenght())
        __n = dataLenght();

    __pxData = &m_xData.data()[dataLenght() - __n];
    __pyData = &m_yData.data()[dataLenght() - __n];
}

template <class T>
void SampledSignalT<T>::setFrq(double __frq)
{
    if(__frq != m_frq)
    {
        m_frq = __frq;
        m_period = 1.f/m_frq;
        clear();
    }
}

template <class T>
void SampledSignalT<T>::setPeriod(double __period)
{
    if(__period != m_period)
    {
        m_period = __period;
        m_frq = 1.f/m_period;
        clear();
    }
}

template <class T>
void SampledSignalT<T>::setMaxNumOfSamles(int __max)
{
    if(__max != m_maxNumOfSamples)
    {
        m_maxNumOfSamples = __max;
        m_xData.reserve(m_maxNumOfSamples);
        m_yData.reserve(m_maxNumOfSamples);
    }
}

template <class T>
void SampledSignalT<T>::appendY(T *__pyData, int __count)
{
    if(m_maxNumOfSamplesIsLimited)
    {
        if(dataLenght() + __count >= m_maxNumOfSamples)
        {
            m_yData.remove(0, __count);
            m_xData.remove(0, __count);
        }
    }

    for (int i = 0; i < __count; i++)
    {
        m_yData.append(__pyData[i]);
        m_xData.append(m_time);
        m_time+=m_period;
    }
}

template <class T>
void SampledSignalT<T>::appendY(T __yData)
{
    if(m_maxNumOfSamplesIsLimited)
    {
        if(dataLenght() + 1 >= m_maxNumOfSamples)
        {
            m_yData.remove(0, 1);
            m_xData.remove(0, 1);
        }
    }

    m_yData.append(__yData);
    m_xData.append(m_time);
    m_time += m_period;
}
























