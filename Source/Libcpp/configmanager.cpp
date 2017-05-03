#include "configmanager.h"
#include "ancestry.h"
#include "global.h"
#include <QXmlStreamReader>
#include <QFile>
#include <QDebug>

ConfigManager::ConfigManager(QObject *parent) :
    QObject(parent)
{ 
}

void ConfigManager::setFileName(QString __name)
{
    if(__name != m_fileName)
    {
        m_fileName = __name;
        emit fileNameChanged();
    }
}

void ConfigManager::setPlotSetting(QVariantList __plotSetting)
{
    if(/*__plotSetting != m_plotSetting && */!__plotSetting.isEmpty())
    {
        m_plotSetting = __plotSetting;
        emit plotSettingChanged();
    }
}

bool ConfigManager::read()
{
    QString name = m_fileName;

    if(m_fileName.contains("file:///"))
        name = name.remove("file:///");

    Ancestry configFile;

    if(!configFile.loadFromXML(name))
    {
        qCritical("errore nel caricamento file");
        return false;
    }

    m_plotList.clear();

    QVector<QVariant> list;

    //molto semplice tutti i figli del livello graphs sono i nomi dei plot da fare
    m_plotList = configFile.getChild(XML_GRAPHS)->childrenNames();
    emit plotListChanged();

    //ora bisogna pescare le proprietà: bene nulla di più facile con la funzione getSubAttributes

    foreach (QString plot, m_plotList) {
        Ancestry *plotChild = configFile.getChild(XML_GRAPHS)->getChild(plot);
        Ancestry *propertiesChild = plotChild->getChild(XML_PROPERTIES);
        if(propertiesChild != NULL)
        {
            //dentro a propertiesChild ho tutte le mie belle proprietà
            QMap<QString,QString> map = propertiesChild->getSubAttributes();
            //qDebug()<<"keys"<<map.keys();
            list << "$Plot";
            list << "name";
            list << plot;
            foreach (QString key, map.keys()) {
                list << key << map[key];
            }

            //ben ora che ho messo le proprietà generali del grafico vado a completare le proprietà delle singole tracce
            //inizio col cercare se c'è scritto qualcosa
            Ancestry *trackChild = plotChild->getChild(XML_TRACKS);
            if(trackChild != NULL)
            {
                QMap<QString,QVariantList> mapTrack;
                int nTrack = 0;
                foreach (Ancestry *track, trackChild->getChildren()) {
                    mapTrack["tColor"]<<track->getAttribute(ATT_COLOR);
                    mapTrack["tThick"]<<track->getAttribute(ATT_THICK);
                    mapTrack["tName"]<<track->name();
                    nTrack++;
                }

                list << "maxTracks" << nTrack;
                foreach (QString key, mapTrack.keys()) {
                    QVariant v;
                    v = mapTrack[key];
                    list << key << v;
                }
            }

            list << "&Plot";
        }
        else
        {
            qCritical() << ("file XML corrotto");
            return false;
        }
    }
    qDebug() << list;
    qDebug() << "File" << name << "correctly loaded";
    emit plotListChanged();

    setPlotSetting(list.toList());
    return true;
}
