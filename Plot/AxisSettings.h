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
    Q_PROPERTY(qreal pix READ getPixels WRITE setPixels NOTIFY axisChanged)
    Q_PROPERTY(qreal refreshShift READ getRefreshShift WRITE setRefreshShift NOTIFY refreshShiftChanged)
    Q_PROPERTY(qreal refreshShiftPix READ getRefreshShiftPix NOTIFY refreshShiftChanged)
    Q_PROPERTY(int gridNumLines READ getNumMajGridLines WRITE setNumMajGridLines NOTIFY axisChanged)
    Q_PROPERTY(int subGridNumLines READ getNumMinGridLines WRITE setNumMinGridLines NOTIFY axisChanged)
    Q_PROPERTY(QStringList gridLables READ getMajGridLabels NOTIFY axisChanged)
    Q_PROPERTY(QStringList subGridLables READ getMinGridLabels NOTIFY axisChanged)
    Q_PROPERTY(QString unitOfMeasure READ getUnitOfMeasure WRITE setUnitOfMeasure NOTIFY axisChanged)

public:

    explicit AxisSettings(QObject *__pParent = 0):QObject(__pParent){}
    AxisSettings(const AxisSettings &__setting):QObject(NULL){
        *this = __setting;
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
     * @brief getPixels
     * @return the axis lenght in pixel
     */
    qreal getPixels(){return m_axis.pix;}
    /**
     * @brief getRefreshShift
     * @return
     */
    qreal getRefreshShift(){return m_axis.refreshShift;}
    /**
     * @brief getRefreshShiftPix
     * @return
     */
    qreal getRefreshShiftPix(){return m_axis.refreshShiftPix;}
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
    /**
     * @brief getResol
     * @return
     */
    qreal getResol(){return m_axis.resol;}

    /**
     * @brief toPix, convert a physical value to pixel
     * @return the pixel value of the real value passed as parameter
     */
    Q_INVOKABLE virtual qreal toPix(qreal ){return 0.0;}
    /**
     * @brief toPix, convert a physical value to pixel
     * @return the pixel value of the real value passed as parameter
     */
    Q_INVOKABLE virtual qreal toPix(QString ){return 0.0;}
    /**
     * @brief pixToPhyStr, convert the picel value to a physical value
     * @return thee physical value of the pixel as a string
     */
    Q_INVOKABLE virtual QString pixToPhyStr(qreal){return "";}
    /**
     * @brief pixToPhy, convert the picel value to a physical value
     * @return thee physical value of the pixel
     */
    Q_INVOKABLE virtual qreal pixToPhy(qreal){return 0.0;}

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

signals:
    /**
     * @brief axisChanged, signal emitted when the axis parametrs change
     */
    void axisChanged();
    /**
     * @brief refreshShiftChanged
     */
    void refreshShiftChanged();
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
     * @brief setRefreshShift
     * @param __shift
     */
    void setRefreshShift(qreal __shift){if(m_axis.refreshShift != __shift){m_axis.refreshShift = __shift; updateRefreshShiftPix(); emit refreshShiftChanged();}}
    /**
     * @brief setPixels, sets the axis pixel length
     * @param __pix
     */
    void setPixels(qreal __pix){if(m_axis.pix != __pix){m_axis.pix = __pix; updateResol(); updateGridLabels(); emit axisChanged();}}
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

    /**
     * @brief shift, shifts the axis max and min of __shift
     * @param __shift
     */
    void shift(qreal __shift);
    /**
     * @brief updateGridLabels, upgrade the axis' labels
     */
    virtual void updateGridLabels();

protected:
    /**
     * @brief updateResol
     */
    virtual void updateResol();
    /**
     * @brief updateRefreshShiftPix
     */
    virtual void updateRefreshShiftPix();

    struct axis_settings_t
    {
        QString strMax;               /*< Maximum physical value as a string*/
        QString strMin;               /*< Minimum physical value as a string*/
        qreal max;                    /*< Maximum physical value as a real*/
        qreal min;                    /*< Minimum physical value as a real*/
        bool maxIsValidReal;              /*< if true max value is valid */
        bool minIsValidReal;              /*< if true min value is valid */
        qreal resol;                  /*< resolution [(physical min - physical max) / pixels]*/
        qreal refreshShift;           /*< shift done during a refresh, usually for real time graph. Physical value shift*/
        qreal refreshShiftPix;        /*< shift done during a refresh, usually for real time graph. Pixels shift*/
        qreal pix;                    /*< Pixels on axis*/
        int   numMajGridLines;        /*< Major grid's lines number*/
        int   numMinGridLines;        /*< Minor grid's lines number*/
        QStringList majGridLabels;    /*< Major grid labels*/
        QStringList minGridLabels;    /*< Minor grid labels*/
        QString unitOfMeasure;        /*< Axis's unit of measure*/

        axis_settings_t()
        {
            majGridLabels.clear();
            minGridLabels.clear();
            unitOfMeasure.clear();
            strMax = "100.0";
            strMin = "0.0";
            max = 100;
            min = 0;
            resol = 1.0;
            refreshShift = 50;
            refreshShiftPix = 50;
            maxIsValidReal = true;
            minIsValidReal = true;
            pix = 100;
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
            this->resol = __setting.resol;
            this->refreshShift = __setting.refreshShift;
            this->refreshShiftPix = __setting.refreshShiftPix;
            this->pix = __setting.pix;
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
};

/**
 * @brief The AxisXSettings class
 */
class AxisXSettings: public AxisSettings
{
    Q_OBJECT

public:
    explicit AxisXSettings(QObject *__pParent = 0):AxisSettings(__pParent){}
    AxisXSettings(const AxisXSettings &__setting):AxisSettings(NULL){
        *this = __setting;
    }

    ~AxisXSettings(){}

    Q_INVOKABLE virtual qreal toPix(qreal __x);
    Q_INVOKABLE virtual qreal toPix(QString __x);
    Q_INVOKABLE virtual QString pixToPhyStr(qreal __px);
    Q_INVOKABLE virtual qreal pixToPhy(qreal __px);
};

/**
 * @brief The AxisYSettings class
 */
class AxisYSettings: public AxisSettings
{
    Q_OBJECT

public:
    explicit AxisYSettings(QObject *__pParent = 0):AxisSettings(__pParent){}
    AxisYSettings(const AxisYSettings &__setting):AxisSettings(NULL){
        *this = __setting;
    }

    ~AxisYSettings(){}

    Q_INVOKABLE virtual qreal toPix(qreal __x);
    Q_INVOKABLE virtual qreal toPix(QString __x);
    Q_INVOKABLE virtual QString pixToPhyStr(qreal __px);
    Q_INVOKABLE virtual qreal pixToPhy(qreal __px);
};

class AxisYYYSettings: public AxisYSettings
{
    Q_OBJECT

public:
    explicit AxisYYYSettings(QObject *__pParent = 0):AxisYSettings(__pParent){}
    AxisYYYSettings(const AxisYYYSettings &__setting):AxisYSettings(NULL){
        *this = __setting;
    }

    ~AxisYYYSettings(){}
};

/**
 * @brief The AxesSettings class, includes x an y settings. This do have only ine signal when both
 * the axes change and not to paint twice the object
 */
class AxesSettings: public QObject
{
    Q_OBJECT

    Q_PROPERTY(AxesSettings* setting READ getSetting WRITE setSetting NOTIFY settingChanged)
    Q_PROPERTY(AxisXSettings* xSetting READ xSetting WRITE setXSetting NOTIFY settingChanged)
    Q_PROPERTY(AxisYSettings* ySetting READ ySetting WRITE setYSetting NOTIFY settingChanged)

public:
    explicit AxesSettings(QObject *__pParent = 0):QObject(__pParent){}
    AxesSettings(const AxesSettings &__setting):QObject(NULL){
        *this = __setting;
    }

    ~AxesSettings(){}

    AxesSettings & operator= (const AxesSettings &__other)
    {
        if (this != &__other) // protect against invalid self-assignment
        {
            this->m_xSetting = __other.m_xSetting;
            this->m_ySetting = __other.m_ySetting;
            emit settingChanged();
        }
        // by convention, always return *this
        return *this;
    }

    AxesSettings* getSetting(){return this;}
    AxisXSettings* xSetting(){return &m_xSetting;}
    AxisYSettings* ySetting(){return &m_ySetting;}

signals:
    void settingChanged();

public slots:
    void setSetting(AxesSettings *__pSetting){*this = *__pSetting; emit settingChanged();}
    void setXSetting(AxisXSettings *__pSetting){m_xSetting = *__pSetting; emit settingChanged();}
    void setYSetting(AxisYSettings *__pSetting){m_ySetting = *__pSetting; emit settingChanged();}

protected:
    AxisXSettings m_xSetting;
    AxisYSettings m_ySetting;
};


#endif // AXISSETTINGS_H
