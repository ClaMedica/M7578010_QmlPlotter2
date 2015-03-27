#include "configmanager.h"
#include "ancestry.h"
#include <QXmlStreamReader>
#include <QFile>
#include <QDebug>

ConfigManager::ConfigManager(QObject *parent) :
    QObject(parent)
{ 
}

void ConfigManager::setFileName(QString __name)
{
    if(__name!=m_fileName)
    {
        m_fileName=__name;
        emit fileNameChanged();
    }
}

void ConfigManager::setPlotSetting(QVariantList __plotSetting)
{
    if(__plotSetting != m_plotSetting && !__plotSetting.isEmpty())
    {
        m_plotSetting=__plotSetting;
        emit plotSettingChanged();
    }
}

void ConfigManager::read()
{
    QString name;
    name=m_fileName;
    if(m_fileName.contains("file:///"))
        name=name.remove("file:///");

    Ancestry configFile;

    configFile.loadFromXML(name);
    qDebug()<<"Carico file configurazione plot da: "<<name;

    m_plotList.clear();

    QVector<QVariant> list;

    //molto semplice tutti i figli del livello graphs sono i nomi dei plot da fare
    m_plotList=configFile.child("Graphs")->childrenNames();
    emit plotListChanged();

    //ora bisogna pescare le proprietà: bene nulla di più facile con la funzione getSubAttributes

    foreach (QString plot, m_plotList) {
        Ancestry *subLev=configFile.child(QStringList()<<"Graphs"<<plot<<"Properties");
        if(subLev!=NULL)
        {
        //dentro a sub lev ho tutte le mie belle proprietà
        QMap<QString,QString> map=subLev->getSubAttributes();
        list<<"$Plot";
        list<<"name";
        list<<plot;
        foreach (QString key, map.keys()) {
            list<<key<<map[key];
        }
        list<<"&Plot";
        }
        else
        {
            qDebug()<<"file xml corrupted";
            return;
        }
    }

    emit plotListChanged();

    setPlotSetting(list.toList());
}
