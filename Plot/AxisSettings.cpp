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
            updateResol();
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
            updateResol();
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
        updateResol();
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

void AxisSettings::shift(qreal __shift)
{
    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
        return;
    m_axis.max += __shift;
    m_axis.min += __shift;
    convertAxisMinToString(&m_axis);
    updateGridLabels();
    emit axisChanged();
}

void AxisSettings::updateGridLabels()
{
    upgradeLabelsAxis(&m_axis);
}

void AxisSettings::updateResol()
{
    qreal delta;
    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
    {
        m_axis.resol = 1.0;
        return;
    }
    delta = m_axis.max - m_axis.min;
    if (delta == 0 || m_axis.pix <= 0)
    {
        m_axis.resol = 1.0;
        return;
    }
    m_axis.resol = delta/m_axis.pix;
    updateRefreshShiftPix();
}

void AxisSettings::updateRefreshShiftPix()
{
   if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
   {
       m_axis.refreshShiftPix = 1.0;
       return;
   }
   if(m_axis.resol == 0 || m_axis.refreshShift == 0)
   {
       m_axis.refreshShiftPix = 1.0;
       return;
   }
   m_axis.refreshShiftPix = m_axis.refreshShift / m_axis.resol;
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
            __pAxis->majGridLabels.append(QString().sprintf("%.0f", majCurr));
        else
            __pAxis->majGridLabels.append(QString().sprintf("%.2f", majCurr));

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

    return true;
}

/*********************************************************************************
 ******************************** AxisXSettings ***********************************
 ********************************************************************************/
qreal AxisXSettings::toPix(qreal __x)
{
    qreal m, q;
    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
        return 0.0;

    m = m_axis.pix /(m_axis.max - m_axis.min);
    q = m*m_axis.min;
    return (__x*m-q);
}

qreal AxisXSettings::toPix(QString __x)
{
    bool ok = false;
    qreal rx;

    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
        return 0.0;

    rx = __x.toFloat(&ok);
    if(ok)
        return toPix(rx);

    return 0.0;
}

QString AxisXSettings::pixToPhyStr(qreal __px)
{

    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
        return "";

    return QString().sprintf("%10.2f", pixToPhy(__px));
}

qreal AxisXSettings::pixToPhy(qreal __px)
{
    qreal m, q;

    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
        return 0.0;

    m = (m_axis.max - m_axis.min)/m_axis.pix;
    q = m_axis.min;

    return (__px*m+q);
}

/*********************************************************************************
 ******************************** AxisYSettings ***********************************
 ********************************************************************************/
qreal AxisYSettings::toPix(qreal __y)
{
    qreal m, q;
    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
        return 0.0;

    m = m_axis.pix /(m_axis.min - m_axis.max);
    q = m*m_axis.max;
    return (__y*m-q);

}

qreal AxisYSettings::toPix(QString __y)
{
    bool ok = false;
    qreal ry;

    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
        return 0.0;

    ry = __y.toFloat(&ok);
    if(ok)
        return toPix(ry);

    return 0.0;
}

QString AxisYSettings::pixToPhyStr(qreal __py)
{
    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
        return "";

    return QString().sprintf("%10.2f", pixToPhy(__py));
}

qreal AxisYSettings::pixToPhy(qreal __py)
{
    qreal m, q;
    if(!m_axis.minIsValidReal || !m_axis.maxIsValidReal)
        return 0.0;

    m = (m_axis.min - m_axis.max)/m_axis.pix;
    q = m_axis.max;
    return (__py*m+q);
}
