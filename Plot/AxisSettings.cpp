/**
  * @file		AxisSettings.cpp
  * @brief		Graph's axis setting
  *
  * @author		Nicola
  * @date		06/11/2013
  * @version	01.00
*/
#include "AxisSettings.h"

/*********************************************************************************
 ******************************** AxisSettings ***********************************
 ********************************************************************************/

void AxisSettings::setPhyMax(QString __max)
{
    if(m_axis.strMax != __max)
    {
        m_axis.strMax = __max;
        if(convertAxisMaxToReal(&m_axis))
        {
            updateGridLabels();
            emit axisChanged();
        }
    }
}

void AxisSettings::setPhyMin(QString __min)
{
    if(m_axis.strMin != __min)
    {
        m_axis.strMin = __min;
        if(convertAxisMinToReal(&m_axis))
        {
            updateGridLabels();
            emit axisChanged();
        }
    }
}

void AxisSettings::setPhyMax(qreal __max)
{
    if(m_axis.max != __max)
    {
        m_axis.max = __max;
        convertAxisMaxToString(&m_axis);
        updateGridLabels();
        emit axisChanged();
    }
}

void AxisSettings::setPhyMin(qreal __min)
{
    if(m_axis.min != __min)
    {
        m_axis.min = __min;
        convertAxisMinToString(&m_axis);
        updateGridLabels();
        emit axisChanged();
    }
}

void AxisSettings::updateGridLabels()
{
    upgradeLabelsAxis(&m_axis);
}

bool  AxisSettings::convertAxisMinToReal(axis_settings_t *__pAxis)
{
    bool ok = false;

    __pAxis->min = __pAxis->strMin.toFloat(&ok);

    __pAxis->minIsValidReal = ok;

    if(!__pAxis->minIsValidReal)
        emit wrongAxesPhysicalLimits();
    return __pAxis->minIsValidReal;
}

bool  AxisSettings::convertAxisMaxToReal(axis_settings_t *__pAxis)
{
    bool ok = false;

   __pAxis->max = __pAxis->strMax.toFloat(&ok);

    __pAxis->maxIsValidReal = ok;

    if(!__pAxis->maxIsValidReal)
        emit wrongAxesPhysicalLimits();
    return __pAxis->maxIsValidReal;
}

bool AxisSettings::convertAxisMaxToString(axis_settings_t *__pAxis)
{
    if((__pAxis->max - (qreal)((int)__pAxis->max)) == 0.0)
        __pAxis->strMax = (QString().sprintf("%.0f", __pAxis->max));
    else
        __pAxis->strMax = (QString().sprintf("%.2f", __pAxis->max));

     return true;
}

bool AxisSettings::convertAxisMinToString(axis_settings_t *__pAxis)
{
    if((__pAxis->min - (qreal)((int)__pAxis->min)) == 0.0)
        __pAxis->strMin = (QString().sprintf("%.0f", __pAxis->min));
    else
        __pAxis->strMin = (QString().sprintf("%.2f", __pAxis->min));

    return true;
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

    if(!__pAxis->minIsValidReal || !__pAxis->maxIsValidReal)
        return false;
    if(__pAxis->numMajGridLines <= 0)
        return false;

    distMaj = abs(__pAxis->min -__pAxis->max)/(__pAxis->numMajGridLines-1);
    distMin = distMaj/(__pAxis->numMinGridLines+1);
    for (i = 0; i < __pAxis->numMajGridLines; i++)
    {
        majCurr = __pAxis->min + i*distMaj;
        if((majCurr - (qreal)((int)majCurr)) == 0.0)
        {
            __pAxis->majGridLabels.append(QString().sprintf("%.0f", majCurr));
            __pAxis->minGridLabels.append("");
        }else
        {
            __pAxis->majGridLabels.append(QString().sprintf("%.2f", majCurr));
            __pAxis->minGridLabels.append("");
        }
        if( i < __pAxis->numMajGridLines - 1)
        {
            for(k = 0; k < __pAxis->numMinGridLines; k++)
            {
                minCurr = majCurr+distMin*(k+1);
                if((minCurr - (qreal)((int)minCurr)) == 0.0)
                    __pAxis->minGridLabels.append(QString().sprintf("%.0f", minCurr));
                else
                    __pAxis->minGridLabels.append(QString().sprintf("%.2f", minCurr));
            }
        }
    }

    if(m_invert)
    {
        QStringList strListCpy =  __pAxis->majGridLabels;
         __pAxis->majGridLabels.clear();
        for(int i = 0; i < strListCpy.length(); i++)
            __pAxis->majGridLabels.append(strListCpy.at(strListCpy.length()-1-i));

        strListCpy =  __pAxis->minGridLabels;
         __pAxis->minGridLabels.clear();
        for(int i = 0; i < strListCpy.length(); i++)
            __pAxis->minGridLabels.append(strListCpy.at(strListCpy.length()-1-i));
    }

    return true;
}
