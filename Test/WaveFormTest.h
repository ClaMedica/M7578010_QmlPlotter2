/**
  * @file		WaveFormTest.h
  * @brief		Generate test waveform with the desired frequency
  *
  * @author		Nicola
  * @date		11/11/2013
  * @version	01.00
*/

#ifndef WAVEFORMTEST_H
#define WAVEFORMTEST_H

#include <QObject>
#include <QTimer>
#include <math.h>
#include "../Source/Libcpp/Vect.h"
#include "../Source/Libcpp/SimpleTCPChannel.h"

class WaveFormTest : public QObject
{
    Q_OBJECT
    Q_PROPERTY( int serverPort READ serverPort )
    Q_PROPERTY( QString serverAddress READ serverAddress)

    Q_PROPERTY(QVariantList waveformSin0 READ getWaveformSin0 WRITE setWaveformSin0 NOTIFY waveformChanged)
    Q_PROPERTY(QVariantList waveformSin1 READ getWaveformSin1 WRITE setWaveformSin1 NOTIFY waveformChanged)
    Q_PROPERTY(QVariantList waveformSin2 READ getWaveformSin2 WRITE setWaveformSin2 NOTIFY waveformChanged)
    Q_PROPERTY(QVariantList waveformSin3 READ getWaveformSin3 WRITE setWaveformSin3 NOTIFY waveformChanged)

    Q_PROPERTY(qreal samplingFrq READ getFrq WRITE setFrq NOTIFY frqChanged)
    Q_PROPERTY(qreal samplingPeriod READ getPeriod WRITE setPeriod NOTIFY frqChanged)

public:
    explicit WaveFormTest(QObject *parent = 0);
    ~WaveFormTest(){}

    enum waveforms_t
    {
        EWAVEFORM_SINE_0 = 0,
        EWAVEFORM_SINE_1,
        EWAVEFORM_SINE_2,
        EWAVEFORM_SINE_3,
        EWAVEFORM_NUM
    };

    int serverPort() const { return m_pTCPServer->serverPort(); }
    QString serverAddress() const { return m_pTCPServer->serverAddress().toString(); }

    qreal getFrq(){return m_frq;}
    qreal getPeriod(){return m_period;}

    QVariantList getWaveformSin0(){return m_waveformSetting[EWAVEFORM_SINE_0];}
    QVariantList getWaveformSin1(){return m_waveformSetting[EWAVEFORM_SINE_1];}
    QVariantList getWaveformSin2(){return m_waveformSetting[EWAVEFORM_SINE_2];}
    QVariantList getWaveformSin3(){return m_waveformSetting[EWAVEFORM_SINE_3];}

    Q_INVOKABLE void start(){m_pTCPServer->listen();}

signals:
    void waveformChanged();
    void frqChanged();

public slots:
    void setFrq(qreal __frq);
    void setPeriod(qreal __period);

    void setWaveformSin0(QVariantList __setting);
    void setWaveformSin1(QVariantList __setting);
    void setWaveformSin2(QVariantList __setting);
    void setWaveformSin3(QVariantList __setting);

protected slots:
    void onTimeout();

protected:
    void setWaveform(waveforms_t __type, QVariantList __setting);

    SimpleTCPChannel *m_pTCPServer;

    qreal m_frq;    //sampling frq
    qreal m_period; //period

    qreal m_frqWaveform[EWAVEFORM_NUM];
    qreal m_amplitudine[EWAVEFORM_NUM];
    qreal m_offset[EWAVEFORM_NUM];
    qreal m_phase[EWAVEFORM_NUM];
    bool m_enable[EWAVEFORM_NUM];

    QVariantList m_waveformSetting[EWAVEFORM_NUM];

    QTimer m_timer;
    qreal m_currTime;
    qreal m_startTime;
    qreal m_endTime;
    FloatVect m_sample[EWAVEFORM_NUM];
};

#endif // WAVEFORMTEST_H
