/**
  * @file		WaveFormTest.h
  * @brief		Generate test waveform with the desired frequency
  *
  * @author		Nicola
  * @date		11/11/2013
  * @version	01.00
*/
#include "WaveFormTest.h"

#define TIMER_TIMEOUT_TIME_MS   75

#define PI 3.14159265

WaveFormTest::WaveFormTest(QObject *parent) :
    QObject(parent)
{
    m_pTCPServer = new SimpleTCPChannel(QHostAddress::LocalHost, 2000);
    m_frq = 10.0;
    m_period = 0.1;

    m_currTime = 0;
    m_startTime = 0;
    m_endTime = 0;

    for(int i = 0; i < EWAVEFORM_NUM; i++)
    {
        m_sample[i].vect.clear();
        m_amplitudine[i] = 10;
        m_offset[i] = 0;
        m_frqWaveform[i] = 1;
        m_enable[i] = true;
    }
    connect(&m_timer, SIGNAL(timeout()), this, SLOT(onTimeout()));
    m_timer.start(TIMER_TIMEOUT_TIME_MS);
}

void WaveFormTest::onTimeout()
{
    bool entWhile = false;

    m_timer.start(TIMER_TIMEOUT_TIME_MS);

    for(int i = 0; i < EWAVEFORM_NUM; i++)
        m_sample[i].vect.clear();
    m_endTime += TIMER_TIMEOUT_TIME_MS/1000.0;

    while(m_startTime <= m_endTime)
    {
        entWhile = true;
        m_sample[EWAVEFORM_SINE_0].vect.append(m_amplitudine[EWAVEFORM_SINE_0]*sin(2*PI*m_frqWaveform[EWAVEFORM_SINE_0]*m_currTime + m_phase[EWAVEFORM_SINE_0]) + m_offset[EWAVEFORM_SINE_0]);
        m_sample[EWAVEFORM_SINE_1].vect.append(m_amplitudine[EWAVEFORM_SINE_1]*sin(2*PI*m_frqWaveform[EWAVEFORM_SINE_1]*m_currTime + m_phase[EWAVEFORM_SINE_1]) + m_offset[EWAVEFORM_SINE_1]);
        m_sample[EWAVEFORM_SINE_2].vect.append(m_amplitudine[EWAVEFORM_SINE_2]*sin(2*PI*m_frqWaveform[EWAVEFORM_SINE_2]*m_currTime + m_phase[EWAVEFORM_SINE_2]) + m_offset[EWAVEFORM_SINE_2]);
        m_sample[EWAVEFORM_SINE_3].vect.append(m_amplitudine[EWAVEFORM_SINE_3]*sin(2*PI*m_frqWaveform[EWAVEFORM_SINE_3]*m_currTime + m_phase[EWAVEFORM_SINE_3]) + m_offset[EWAVEFORM_SINE_3]);

        m_currTime += m_period;
        m_startTime += m_period;
    }

    if(entWhile)
    {
        QByteArray block;
        QDataStream out(&block, QIODevice::WriteOnly);

        qint32 numChanEn = 0;
        if(m_enable[EWAVEFORM_SINE_0])
            numChanEn++;
        if(m_enable[EWAVEFORM_SINE_1])
            numChanEn++;
        if(m_enable[EWAVEFORM_SINE_2])
            numChanEn++;
        if(m_enable[EWAVEFORM_SINE_3])
            numChanEn++;

        out << (qint32)numChanEn;
        qint32 numData;
        for(int n = 0; n < EWAVEFORM_NUM; n++)
        {
            if(m_enable[n])
            {
                out << (qint32)n;
                numData = (qint32)m_sample[n].vect.count();
                out << numData;
                for(int i = 0; i < m_sample[n].vect.count(); i++)
                    out << m_sample[n].vect.data()[i];
            }
        }
        m_pTCPServer->sendData(block.data(), block.length());
    }

}

void WaveFormTest::setWaveformSin0(QVariantList __setting)
{
    if(__setting != m_waveformSetting[EWAVEFORM_SINE_0])
    {
        setWaveform(EWAVEFORM_SINE_0, __setting);
        emit waveformChanged();
    }
}

void WaveFormTest::setWaveformSin1(QVariantList __setting)
{
    if(__setting != m_waveformSetting[EWAVEFORM_SINE_1])
    {
        setWaveform(EWAVEFORM_SINE_1, __setting);
        emit waveformChanged();
    }
}

void WaveFormTest::setWaveformSin2(QVariantList __setting)
{
    if(__setting != m_waveformSetting[EWAVEFORM_SINE_2])
    {
        setWaveform(EWAVEFORM_SINE_2, __setting);
        emit waveformChanged();
    }
}

void WaveFormTest::setWaveformSin3(QVariantList __setting)
{
    if(__setting != m_waveformSetting[EWAVEFORM_SINE_3])
    {
        setWaveform(EWAVEFORM_SINE_3, __setting);
        emit waveformChanged();
    }
}

void WaveFormTest::setWaveform(waveforms_t __type, QVariantList __setting)
{
    if(__setting.count() < 5)
        return;
    m_enable[__type] = __setting.at(0).toBool();
    m_frqWaveform[__type] = __setting.at(1).toFloat();
    m_amplitudine[__type] = __setting.at(2).toFloat();
    m_offset[__type] = __setting.at(3).toFloat();
    m_phase[__type] = __setting.at(4).toFloat();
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
