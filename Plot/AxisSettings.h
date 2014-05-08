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

    Q_PROPERTY(QString maxStr READ getPhyMaxStr WRITE setPhyMax NOTIFY axisChanged)
    Q_PROPERTY(QString minStr READ getPhyMinStr WRITE setPhyMin NOTIFY axisChanged)
    Q_PROPERTY(qreal max READ getPhyMax WRITE setPhyMax NOTIFY axisChanged)
    Q_PROPERTY(qreal min READ getPhyMin WRITE setPhyMin NOTIFY axisChanged)
    Q_PROPERTY(int gridNumLines READ getNumMajGridLines WRITE setNumMajGridLines NOTIFY axisChanged)
    Q_PROPERTY(int subGridNumLines READ getNumMinGridLines WRITE setNumMinGridLines NOTIFY axisChanged)
    Q_PROPERTY(QStringList gridLables READ getMajGridLabels NOTIFY axisChanged)
    Q_PROPERTY(QStringList subGridLables READ getMinGridLabels NOTIFY axisChanged)
    Q_PROPERTY(QString unitOfMeasure READ getUnitOfMeasure WRITE setUnitOfMeasure NOTIFY axisChanged)
    Q_PROPERTY(bool invert READ invert WRITE setInvert NOTIFY axisChanged)

public:

    explicit AxisSettings(QObject *__pParent = 0):QObject(__pParent){m_invert = false;}
    AxisSettings(const AxisSettings &__setting):QObject(NULL){
        *this = __setting;
        m_invert = false;
    }

    ~AxisSettings(){}
    /**
     * @brief getPhyMaxStr
     * @return a string containing maximum physical values
     */
    QString getPhyMaxStr(){return m_axis.strMax;}
    /**
     * @brief getPhyMinStr
     * @return a string containing the minumum physical value
     */
    QString getPhyMinStr(){return m_axis.strMin;}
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

    bool invert(){return m_invert;}

    AxisSettings & operator= (const AxisSettings &__other)
    {
        if (this != &__other) // protect against invalid self-assignment
        {
            this->m_axis = __other.m_axis;

            this->convertAxisMaxToReal(&this->m_axis);
            this->convertAxisMinToReal(&this->m_axis);
            this->upgradeLabelsAxis(&this->m_axis);
        }
        // by convention, always return *this
        return *this;
    }

    Q_INVOKABLE QString getInvGridLabel(int __index){if(__index>=m_axis.majGridLabels.length()) return ""; return m_axis.majGridLabels.at(m_axis.majGridLabels.length()-1-__index);}
    Q_INVOKABLE QString getInvSubGridLabel(int __index){if(__index>=m_axis.minGridLabels.length()) return ""; return m_axis.minGridLabels.at(m_axis.minGridLabels.length()-1-__index);}
    Q_INVOKABLE QString getGridLabel(int __index){if(__index>=m_axis.majGridLabels.length()) return ""; return m_axis.majGridLabels.at(__index);}
    Q_INVOKABLE QString getSubGridLabel(int __index){if(__index>=m_axis.minGridLabels.length()) return ""; return m_axis.minGridLabels.at(__index);}

signals:
    /**
     * @brief axisChanged, signal emitted when the axis parametrs change
     */
    void axisChanged();
    /**
     * @brief wrongAxesPhysicalLimits, signal emitted when a physical limit can not be converted
     */
    void wrongAxesPhysicalLimits();

public slots:
    /**
     * @brief setPhyMax, sets the maximum physica value
     * @param __max
     */
    virtual void setPhyMax(QString __max);
    /**
     * @brief setPhyMin, sets the minimum physical value
     * @param __min
     */
    virtual void setPhyMin(QString __min);
    /**
     * @brief setPhyMax, sets the maximum physical value
     * @param __max
     */
    virtual void setPhyMax(qreal __max);
    /**
     * @brief setPhyMin, sets the miimum physical value
     * @param __min
     */
    virtual void setPhyMin(qreal __min);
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

    void setInvert(bool __invert){if(m_invert == __invert)return; m_invert = __invert; emit axisChanged();}
    /**
     * @brief updateGridLabels, upgrade the axis' labels
     */
    virtual void updateGridLabels();

protected:

    struct axis_settings_t
    {
        QString strMax;              /*< Maximum physical value as a string*/
        QString strMin;              /*< Minimum physical value as a string*/
        qreal max;                   /*< Maximum physical value as a real*/
        qreal min;                   /*< Minimum physical value as a real*/
        bool maxIsValidReal;         /*< if true max value is valid */
        bool minIsValidReal;         /*< if true min value is valid */
        int  numMajGridLines;        /*< Major grid's lines number*/
        int  numMinGridLines;        /*< Minor grid's lines number*/
        QStringList majGridLabels;   /*< Major grid labels*/
        QStringList minGridLabels;   /*< Minor grid labels*/
        QString unitOfMeasure;       /*< Axis's unit of measure*/

        axis_settings_t()
        {
            majGridLabels.clear();
            minGridLabels.clear();
            unitOfMeasure.clear();
            strMax = "100.0";
            strMin = "0.0";
            max = 100;
            min = 0;
            maxIsValidReal = true;
            minIsValidReal = true;
            numMajGridLines = 5;
            numMinGridLines = 2;
        }

        axis_settings_t(axis_settings_t &__setting)
        {
            *this = __setting;
        }

        inline axis_settings_t& operator = (const axis_settings_t &__setting)
        {
            this->strMax = __setting.strMax;
            this->strMin = __setting.strMin;
            this->max = __setting.max;
            this->min = __setting.min;
            this->minIsValidReal = __setting.minIsValidReal;
            this->maxIsValidReal = __setting.maxIsValidReal;
            this->numMajGridLines = __setting.numMajGridLines;
            this->numMinGridLines = __setting.numMinGridLines;
            this->majGridLabels = __setting.majGridLabels;
            this->minGridLabels = __setting.minGridLabels;
            this->unitOfMeasure = __setting.unitOfMeasure;

            return *this;
        }
    };
    virtual bool convertAxisMaxToReal(axis_settings_t *__pAxis);
    virtual bool convertAxisMinToReal(axis_settings_t *__pAxis);
    virtual bool convertAxisMaxToString(axis_settings_t *__pAxis);
    virtual bool convertAxisMinToString(axis_settings_t *__pAxis);
    virtual bool upgradeLabelsAxis(axis_settings_t *__pAxis);

    axis_settings_t m_axis;
    bool m_invert; // so y axis can be printed correctly
};



#endif // AXISSETTINGS_H
