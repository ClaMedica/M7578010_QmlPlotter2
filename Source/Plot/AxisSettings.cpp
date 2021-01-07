/**
  * @file		AxisSettings.cpp
  * @brief		Graph's axis setting
  *
  * @author		Nicola
  * @date		06/11/2013
  * @version	01.00
*/
#include "AxisSettings.h"
#include <QTime>
#include "math.h"
#include "qdebug.h"

/*********************************************************************************
 ******************************** AxisSettings ***********************************
 ********************************************************************************/
AxisSettings::AxisSettings(QObject *__pParent):QObject(__pParent)
{
    connect(this,SIGNAL(axisMinChanged()), this, SLOT(updateGridLabels()));
    connect(this,SIGNAL(axisMaxChanged()), this, SLOT(updateGridLabels()));
    connect(this,SIGNAL(axisChanged()), this, SLOT(updateGridLabels()));
}

AxisSettings::AxisSettings(const AxisSettings &__setting):QObject(NULL)
{
    *this = __setting;
     connect(this,SIGNAL(axisMinChanged()), this, SLOT(updateGridLabels()));
     connect(this,SIGNAL(axisMaxChanged()), this, SLOT(updateGridLabels()));
     connect(this,SIGNAL(axisChanged()), this, SLOT(updateGridLabels()));
}

AxisSettings::~AxisSettings()
{
}

void AxisSettings::updateGridLabels()
{
    //qDebug()<<"updateGridLabels";
    upgradeLabelsAxis(&m_axis);
}

QString AxisSettings::printLabel(qreal __val, axis_format_t __format,
                                 int /*__numDecimal*/, QString __timeDateFormat)
{
    QString label;
    switch(__format)
    {
         case  EFORMAT_INT:
            label = QString().sprintf("%d", (int)__val);
            break;
         case  EFORMAT_FLOAT:
            if((__val - (qreal)((int)__val)) == 0.0)
                label = QString().sprintf("%.0f", __val);
            else
                label = QString().sprintf("%.1f", __val);
            break;
         case  EFORMAT_TIME: {
                qreal val = qRound(__val);
                label = QTime(0,0,0).addMSecs(val*1000).toString(__timeDateFormat);
                break;
            }
        case  EFORMAT_DATE:{
            qreal val = qRound(__val);
            label = QTime().addSecs(val).toString(__timeDateFormat);
            break;
        }
        default:
            if((__val - (qreal)((int)__val)) == 0.0)
                label = QString().sprintf("%.0f", __val);
            else
                label = QString().sprintf("%.1f", __val);
            break;
    }
    return label;
}

bool AxisSettings::upgradeLabelsAxis(axis_settings_t *__pAxis)
{
    int i, k;
    qreal distMaj = 0;
    qreal distMin = 0;
    qreal majCurr = 0;
    qreal minCurr = 0;
    __pAxis->majGridLabels.clear();
    __pAxis->minGridLabels.clear();

    if(__pAxis->numMajGridLines <= 0)
        return false;

    if (__pAxis->regolarStep)
    {
        int numGridLanes = __pAxis->max - __pAxis->min;
        for (i = 0; i <= numGridLanes; i++)
        {
            majCurr = __pAxis->min + i;
            __pAxis->majGridLabels.append(printLabel(majCurr, m_axis.axisFormat, m_axis.numberDecimalMaj, m_axis.dateTimeFormatMaj));
            __pAxis->minGridLabels.append("");
        }
    }
    else
    {
        distMaj = fabs(__pAxis->min - __pAxis->max) / (__pAxis->numMajGridLines - 1);
        distMin = distMaj / (__pAxis->numMinGridLines + 1);
        for (i = 0; i < __pAxis->numMajGridLines; i++)
        {
            majCurr = __pAxis->min + i * distMaj;
            __pAxis->majGridLabels.append(printLabel(majCurr, m_axis.axisFormat, m_axis.numberDecimalMaj, m_axis.dateTimeFormatMaj));
            __pAxis->minGridLabels.append("");

            if( i < __pAxis->numMajGridLines - 1)
            {
                for(k = 0; k < __pAxis->numMinGridLines; k++)
                {
                    minCurr = majCurr+distMin*(k+1);
                    __pAxis->minGridLabels.append(printLabel(minCurr, m_axis.axisFormat, m_axis.numberDecimalMin, m_axis.dateTimeFormatMin));
                }
            }
        }
    }

    if(m_axis.invert)
    {
        QStringList strListCpy =  __pAxis->majGridLabels;
         __pAxis->majGridLabels.clear();
        for(int i = 0; i < strListCpy.length(); i++)
            __pAxis->majGridLabels.append(strListCpy.at(strListCpy.length() - 1 - i));

        strListCpy =  __pAxis->minGridLabels;
         __pAxis->minGridLabels.clear();
        for(int i = 0; i < strListCpy.length(); i++)
            __pAxis->minGridLabels.append(strListCpy.at(strListCpy.length()-1-i));
    }
    //qDebug()<<"upgradeLabelsAxis";
    emit subGridLablesChanged();
    emit gridLablesChanged();
    return true;
}
