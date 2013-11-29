/**
  * @file		WaveFormTest.h
  * @brief		Generate test waveform with the desired frequency
  *
  * @author		Nicola
  * @date		11/11/2013
  * @version	01.00
*/
#include "WaveFormTest.h"

#define TIMER_TIMEOUT_TIME_MS   50

#define PI 3.14159265

WaveFormTest::WaveFormTest(QObject *parent) :
    QObject(parent)
{
    m_pTCPServer = new SimpleTCPChannel(QHostAddress::LocalHost, 2000);
    m_type = EWAVEFORM_SINE;
    m_frq = 10.0;
    m_period = 0.1;
    m_amplitudine = 10;
    m_offset = 0;
    m_frqWaveform = 1;
    m_currTime = 0;
    m_startTime = 0;
    m_endTime = 0;
    m_sample.vect.clear();
    connect(&m_timer, SIGNAL(timeout()), this, SLOT(onTimeout()));
    m_timer.start(TIMER_TIMEOUT_TIME_MS);
}

void WaveFormTest::onTimeout()
{
    bool entWhile = false;

    m_timer.start(TIMER_TIMEOUT_TIME_MS);

    m_sample.vect.clear();
    m_endTime += TIMER_TIMEOUT_TIME_MS/1000.0;

    while(m_startTime <= m_endTime)
    {
        entWhile = true;
        switch(m_type)
        {
            case EWAVEFORM_SINE:
                m_sample.vect.append(m_amplitudine*sin(2*PI*m_frqWaveform*m_currTime) + m_offset);
                break;
            case EWAVEFORM_SQUARE:
                break;
            case EWAVEFORM_TRIANGLE:
                break;
        }
        m_currTime += m_period;
        m_startTime += m_period;
    }

    if(entWhile)
    {
        QByteArray block;
        QDataStream out(&block, QIODevice::WriteOnly);

        out << (qint32)1;
        out << (qint32)0;
        out << (qint32)m_sample.vect.count();
        for(int i = 0; i < m_sample.vect.count(); i++)
            out << m_sample.vect.data()[i];
        m_pTCPServer->sendData(block.data(), block.length());

        emit sampleChanged();
        emit newSample(m_sample);
    }

}

void WaveFormTest::setType(waveforms_t __type)
{
    if(m_type != __type)
    {
        m_type = __type;
        emit typeChanged();
    }
}
void WaveFormTest::setWaveformFrq(qreal __frq)
{
    if(__frq <= 0)
        __frq = 1;
    if(__frq > 50000)
        __frq = 50000;

    if(m_frqWaveform != __frq)
    {
        m_frqWaveform = __frq;
        m_currTime = 0;
        m_startTime = 0;
        m_endTime = 0;
        emit waveformFrqChanged();
    }
}

void WaveFormTest::setFrq(qreal __frq)
{
    if(__frq <= 0)
        __frq = 1;
    if(__frq > 100000)
        __frq = 100000;

    if(m_frq != __frq)
    {
        m_frq = __frq;
        m_period = 1.0/ m_frq;
        m_currTime = 0;
        m_startTime = 0;
        m_endTime = 0;
        emit frqChanged();
    }
}

void WaveFormTest::setPeriod(qreal __period)
{
    if(__period <= 0)
        __period = 1;
    if(__period < 0.001)
        __period = 0.001;

    if(m_period != __period)
    {
        m_period = __period;
        m_frq = 1.0/ m_period;
        m_currTime = 0;
        m_startTime = 0;
        m_endTime = 0;
        emit frqChanged();
    }

}

void WaveFormTest::setAmplitudine(qreal __amplitudine)
{
    if(m_amplitudine != __amplitudine)
    {
        m_amplitudine = __amplitudine;
        emit amplitudineChanged();
    }
}

void WaveFormTest::setOffset(qreal __offset)
{
    if(m_offset != __offset)
    {
        m_offset = __offset;
        emit offsetChanged();
    }
}
