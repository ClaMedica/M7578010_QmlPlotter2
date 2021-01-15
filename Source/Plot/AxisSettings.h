/**
  * @file		AxisSettings.h
  * @brief		Graph's axis setting
  *
  * @author		Nicola
  * @date		06/11/2013
  * @version	01.00
*/

#ifndef AXISSETTINGS_H
#define AXISSETTINGS_H

#include <QObject>
#include <QStringList>


/**
 * @brief The AxisSettings class
 */
class AxisSettings: public QObject
{
    Q_OBJECT
    Q_ENUMS(axis_format_t)
    Q_PROPERTY(qreal max READ getPhyMax WRITE setPhyMax NOTIFY axisMaxChanged)
    Q_PROPERTY(qreal min READ getPhyMin WRITE setPhyMin NOTIFY axisMinChanged)
    Q_PROPERTY(int gridNumLines READ getNumMajGridLines WRITE setNumMajGridLines NOTIFY axisChanged)
    Q_PROPERTY(int subGridNumLines READ getNumMinGridLines WRITE setNumMinGridLines NOTIFY axisChanged)
    Q_PROPERTY(QStringList gridLables READ getMajGridLabels NOTIFY gridLablesChanged)
    Q_PROPERTY(QStringList subGridLables READ getMinGridLabels NOTIFY subGridLablesChanged)
    Q_PROPERTY(QString unitOfMeasure READ getUnitOfMeasure WRITE setUnitOfMeasure NOTIFY axisChanged)

    Q_PROPERTY(int axisFormat READ axisFormat WRITE setAxisFormat NOTIFY axisChanged)
    Q_PROPERTY(int numberDecimalMaj READ numberDecimalMaj WRITE setNumberDecimalMaj NOTIFY axisChanged)
    Q_PROPERTY(int numberDecimalMin READ numberDecimalMin WRITE setNumberDecimalMin NOTIFY axisChanged)
    Q_PROPERTY(QString dateTimeFormatMaj READ dateTimeFormatMaj WRITE setDateTimeFormatMaj NOTIFY axisChanged)
    Q_PROPERTY(QString dateTimeFormatMin READ dateTimeFormatMin WRITE setDateTimeFormatMin NOTIFY axisChanged)

    Q_PROPERTY(bool invert READ invert WRITE setInvert NOTIFY axisChanged)

    Q_PROPERTY(bool regolarStep READ regolarStep WRITE setRegolarStep)

public:

    enum axis_format_t{
        EFORMAT_INT = 0,
        EFORMAT_FLOAT,
        EFORMAT_TIME,
        EFORMAT_DATE

    };
    explicit AxisSettings(QObject *__pParent = 0);
    AxisSettings(const AxisSettings &__setting);

    ~AxisSettings();

    /**
     * @brief getPhyMax
     * @return the maximum physical value as number
     */
    qreal getPhyMax(){return m_axis.max;}
    /**
     * @brief getPhyMin
     * @return the minimum physical value as a number
     */
    qreal getPhyMin(){return m_axis.min;}
    /**
     * @brief getNumMajGridLines
     * @return the axis' grid lines number
     */
    int   getNumMajGridLines(){return m_axis.numMajGridLines;}
    /**
     * @brief getNumMinGridLines
     * @return the axis' subgrid lines number
     */
    int   getNumMinGridLines(){return m_axis.numMinGridLines; }
    /**
     * @brief getMajGridLabels
     * @return the axis's labels
     */
    QStringList getMajGridLabels(){return m_axis.majGridLabels;}
    /**
     * @brief getMinGridLabels
     * @return the axis' sub labels
     */
    QStringList getMinGridLabels(){return m_axis.minGridLabels;}
    /**
     * @brief getUnitOfMeasure
     * @return the axis unit of measure
     */
    QString getUnitOfMeasure(){return m_axis.unitOfMeasure;}

    int axisFormat(){return (int)m_axis.axisFormat;}
    int numberDecimalMaj(){return m_axis.numberDecimalMaj;}
    int numberDecimalMin(){return m_axis.numberDecimalMin;}
    QString dateTimeFormatMaj(){return m_axis.dateTimeFormatMaj;}
    QString dateTimeFormatMin(){return m_axis.dateTimeFormatMin;}

    bool invert(){return m_axis.invert;}

    bool regolarStep(){return m_axis.regolarStep;}

    AxisSettings & operator= (const AxisSettings &__other)
    {
        if (this != &__other) // protect against invalid self-assignment
        {
            this->m_axis = __other.m_axis;
            this->upgradeLabelsAxis(&this->m_axis);
        }
        // by convention, always return *this
        return *this;
    }

signals:
    /**
     * @brief axisChanged
     */
    void axisChanged();
    /**
     * @brief gridLablesChanged
     */
    void gridLablesChanged();
    /**
     * @brief subGridLablesChanged
     */
    void subGridLablesChanged();
    /**
     * @brief axisMaxChanged
     */

    void axisMaxChanged();

    /**
     * @brief axisMinChanged
     */

    void axisMinChanged();
    /**
     * @brief wrongAxesPhysicalLimits, signal emitted when a physical limit can not be converted
     */
    void wrongAxesPhysicalLimits();

public slots:
    /**
     * @brief setPhyMax, sets the maximum physical value
     * @param __max
     */
    virtual void setPhyMax(qreal __max){if(m_axis.max != __max){m_axis.max = __max; emit axisMaxChanged(); }}
    /**
     * @brief setPhyMin, sets the miimum physical value
     * @param __min
     */
    virtual void setPhyMin(qreal __min){if(m_axis.min != __min){m_axis.min = __min; emit axisMinChanged(); }}
    /**
     * @brief setNumMajGridLines, sets the axis' grid lines
     * @param __num
     */
    void setNumMajGridLines(int __num){if(m_axis.numMajGridLines != __num){m_axis.numMajGridLines = __num; updateGridLabels(); emit axisChanged();}}
    /**
     * @brief setNumMinGridLines, sets the axis's subgrid lines
     * @param __num
     */
    void setNumMinGridLines(int __num){if(m_axis.numMinGridLines != __num){m_axis.numMinGridLines = __num; updateGridLabels(); emit axisChanged();}}
    /**
     * @brief setUnitOfMeasure, sets the axis unit of measure
     * @param __unit
     */
    void setUnitOfMeasure(QString __unit){if(m_axis.unitOfMeasure != __unit){m_axis.unitOfMeasure = __unit;  emit axisChanged();}}

    void setAxisFormat(int __format){if((int)m_axis.axisFormat != __format){m_axis.axisFormat = (axis_format_t)__format;  emit axisChanged();}}
    void setNumberDecimalMaj(int __num){if(m_axis.numberDecimalMaj != __num){m_axis.numberDecimalMaj = __num;  emit axisChanged();}}
    void setNumberDecimalMin(int __num){if(m_axis.numberDecimalMin != __num){m_axis.numberDecimalMin = __num;  emit axisChanged();}}
    void setDateTimeFormatMaj(QString __format){if(m_axis.dateTimeFormatMaj != __format){m_axis.dateTimeFormatMaj = __format;  emit axisChanged();}}
    void setDateTimeFormatMin(QString __format){if(m_axis.dateTimeFormatMin != __format){m_axis.dateTimeFormatMin = __format;  emit axisChanged();}}

    void setInvert(bool __invert){if(m_axis.invert == __invert)return; m_axis.invert = __invert; emit axisChanged();}

    void setRegolarStep(bool __regStep){m_axis.regolarStep = __regStep;}

    /**
     * @brief updateGridLabels, upgrade the axis' labels
     */
    virtual void updateGridLabels();

protected:
    struct axis_settings_t
    {
        qreal max;                   /*< Maximum physical value as a real*/
        qreal min;                   /*< Minimum physical value as a real*/
        int  numMajGridLines;        /*< Major grid's lines number*/
        int  numMinGridLines;        /*< Minor grid's lines number*/
        QStringList majGridLabels;   /*< Major grid labels*/
        QStringList minGridLabels;   /*< Minor grid labels*/

        axis_format_t axisFormat;
        int numberDecimalMaj;
        int numberDecimalMin;
        QString dateTimeFormatMin;
        QString dateTimeFormatMaj;

        QString unitOfMeasure;       /*< Axis's unit of measure*/

        bool invert; // so y axis can be printed correctly
        bool regolarStep;

        axis_settings_t()
        {
            majGridLabels.clear();
            minGridLabels.clear();
            unitOfMeasure.clear();
            max = 100;
            min = 0;
            numMajGridLines = 5;
            numMinGridLines = 2;

            axisFormat = EFORMAT_FLOAT;
            numberDecimalMaj = 1;
            numberDecimalMin = 1;
            dateTimeFormatMaj = "hh:mm:ss.z";
            dateTimeFormatMin = "mm:ss.z";
            invert = false;
        }

        axis_settings_t(axis_settings_t &__setting)
        {
            *this = __setting;
        }

        inline axis_settings_t& operator = (const axis_settings_t &__setting)
        {
            this->max = __setting.max;
            this->min = __setting.min;
            this->numMajGridLines = __setting.numMajGridLines;
            this->numMinGridLines = __setting.numMinGridLines;
            this->majGridLabels = __setting.majGridLabels;
            this->minGridLabels = __setting.minGridLabels;
            this->unitOfMeasure = __setting.unitOfMeasure;

            this->axisFormat = __setting.axisFormat;
            this->numberDecimalMaj = __setting.numberDecimalMaj;
            this->numberDecimalMin = __setting.numberDecimalMin;
            this->dateTimeFormatMaj = __setting.dateTimeFormatMaj;
            this->dateTimeFormatMin = __setting.dateTimeFormatMin;

            this->invert = false;
            return *this;
        }
    };

    virtual bool upgradeLabelsAxis(axis_settings_t *__pAxis);
    virtual QString printLabel(qreal __val, axis_format_t __format, int, QString __timeDateFormat);

    axis_settings_t m_axis;

private:
    void startConnessioni();

};



#endif // AXISSETTINGS_H
