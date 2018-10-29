#ifndef SAMPLEDSIGNALS_H
#define SAMPLEDSIGNALS_H

#include <stdlib.h>

template <class T>
class SampledSignalTBufferT
{

public:
    SampledSignalTBufferT(int __size = 0, int __shift = 0);
    ~SampledSignalTBufferT();

    void reserve(int __size);
    int size(){return m_size;}
    int count(){return m_cnt;}
    T *data() ;
    void remove(int __start, int __count);
    void append(T *__pData, int __count);
    void append(T __data);
    void clear();

protected:
    void alloc(int __size);
    void destroy();

    T *m_pData;
    int m_size;
    int m_cnt;
    int m_shiftBack; // number of data to be deleted when the buffer is full

private:


};

template <class T>
class SampledSignalT
{
public:
    SampledSignalT();
    ~SampledSignalT(){}

    int dataLenght(){return m_xData.count();}
    const T* xData(){return m_xData.data();}
    const T* yData(){return m_yData.data();}

    double frq(){return m_frq;}
    double period(){return m_period;}
    double time(){return m_time;}

    bool maxNumOfSamplesIsLimited(){return m_maxNumOfSamplesIsLimited;}
    int maxNumOfSamles(){return m_maxNumOfSamples;}

    void getLastMsec(double &__msec, T *&__pxData, T *&__pyData, int &__count);
    void getFromToMsec(double &__msecStart, double &__msecEnd, T *&__pxData, T *&__pyData, int &__count);
    void getLastNSamples(int &__n, T *&__pxData, T *&__pyData);

    void setMaxNumOfSamplesIsLimited(bool __isLimit){m_maxNumOfSamplesIsLimited = __isLimit;}
    void setMaxNumOfSamles(int __max);

    virtual void appendY(T *__pyData, int __count);
    virtual void appendY(T __yData);
    virtual void incTime(int __i = 1){m_time += m_period*(double)__i;}

public slots:
    void clear(){m_xData.clear(); m_yData.clear(); m_time = 0;}
    void setFrq(double __frq);
    void setPeriod(double __period);

protected:
    SampledSignalTBufferT<T> m_xData;
    SampledSignalTBufferT<T> m_yData;
    double m_frq;
    double m_period;
    double m_time;
    bool m_maxNumOfSamplesIsLimited;
    int m_maxNumOfSamples;
};

#include "SampledSignals.cpp"


#define SampledSignal SampledSignalT<double>

#endif // SampledSignalTS_H
