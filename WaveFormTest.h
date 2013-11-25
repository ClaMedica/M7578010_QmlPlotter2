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
#include "Vect.h"
#include "SimpleTCPChannel.h"

class WaveFormTest : public QObject
{
    Q_OBJECT
    Q_ENUMS(waveforms_t)
    Q_PROPERTY( int serverPort READ serverPort )
    Q_PROPERTY( QString serverAddress READ serverAddress)
    Q_PROPERTY(waveforms_t type READ getType WRITE setType NOTIFY typeChanged)
    Q_PROPERTY(qreal waveformFrq READ getWaveformFrq WRITE setWaveformFrq NOTIFY waveformFrqChanged)
    Q_PROPERTY(qreal samplingFrq READ getFrq WRITE setFrq NOTIFY frqChanged)
    Q_PROPERTY(qreal samplingPeriod READ getPeriod WRITE setPeriod NOTIFY frqChanged)
    Q_PROPERTY(qreal amplitudine READ getAmplitudine WRITE setAmplitudine NOTIFY amplitudineChanged)
    Q_PROPERTY(qreal offset READ getOffset WRITE setOffset NOTIFY offsetChanged)
    Q_PROPERTY(FloatVect sample READ sample NOTIFY sampleChanged)

public:
    explicit WaveFormTest(QObject *parent = 0);
    ~WaveFormTest(){}

    enum waveforms_t
    {
        EWAVEFORM_SINE = 0,
        EWAVEFORM_SQUARE,
        EWAVEFORM_TRIANGLE
    };

    int serverPort() const { return m_pTCPServer->serverPort(); }
    QString serverAddress() const { return m_pTCPServer->serverAddress().toString(); }

    waveforms_t getType(){return m_type;}
    qreal getWaveformFrq(){return m_frqWaveform;}
    qreal getFrq(){return m_frq;}
    qreal getPeriod(){return m_period;}
    qreal getAmplitudine(){return m_amplitudine;}
    qreal getOffset(){return m_offset;}
    FloatVect sample(){return m_sample;}

    Q_INVOKABLE void start(){m_pTCPServer->listen();}

signals:
    void newSample(FloatVect __sample);
    void typeChanged();
    void waveformFrqChanged();
    void frqChanged();
    void amplitudineChanged();
    void offsetChanged();
    void sampleChanged();

public slots:
    void setType(waveforms_t __type);
    void setWaveformFrq(qreal __frq);
    void setFrq(qreal __frq);
    void setPeriod(qreal __period);
    void setAmplitudine(qreal __amplitudine);
    void setOffset(qreal __offset);

protected slots:
    void onTimeout();

protected:
    SimpleTCPChannel *m_pTCPServer;
    waveforms_t m_type;
    qreal m_frqWaveform;
    qreal m_frq;
    qreal m_period;
    qreal m_amplitudine;
    qreal m_offset;
    QTimer m_timer;
    qreal m_currTime;
    qreal m_startTime;
    qreal m_endTime;
    FloatVect m_sample;
};

#endif // WAVEFORMTEST_H
