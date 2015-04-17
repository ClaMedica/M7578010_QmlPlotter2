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

bool ConfigManager::read()
{
    QString name;
    name=m_fileName;
    if(m_fileName.contains("file:///"))
        name=name.remove("file:///");

    Ancestry configFile;

    if(!configFile.loadFromXML(name))
    {
        qCritical("errore nel caricamento file");
        return false;
    }


    m_plotList.clear();

    QVector<QVariant> list;

    //molto semplice tutti i figli del livello graphs sono i nomi dei plot da fare
    m_plotList=configFile.getChild("Graphs")->childrenNames();
    emit plotListChanged();

    //ora bisogna pescare le proprietà: bene nulla di più facile con la funzione getSubAttributes

    foreach (QString plot, m_plotList) {
        Ancestry *propertiesChild=configFile.getChild("Properties",QStringList()<<"Graphs"<<plot);
        if(propertiesChild!=NULL)
        {
            //dentro a propertiesChild ho tutte le mie belle proprietà
            QMap<QString,QString> map=propertiesChild->getSubAttributes();
            //qDebug()<<"keys"<<map.keys();
            list<<"$Plot";
            list<<"name";
            list<<plot;
            foreach (QString key, map.keys()) {
                list<<key<<map[key];
            }

            //ben ora che ho messo le proprietà generali del grafico vado a completare le proprietà delle singole tracce
            //inizio col cercare se c'è scritto qualcosa

            if(configFile.hasLineage(QStringList()<<XML_GRAPHS<<plot<<XML_TRACKS))
            {
                Ancestry *trackChild=configFile.getChild(XML_TRACKS,QStringList()<<XML_GRAPHS<<plot);
                QMap<QString,QVariantList> mapTrack;
                int nTrack=0;
                foreach (Ancestry *track, trackChild->getChildren()) {
                    mapTrack["tColor"]<<track->getAttribute(XML_COLOR);
                    mapTrack["tThick"]<<track->getAttribute(XML_THICK);
                    mapTrack["tName"]<<track->name();
                    nTrack++;
                }

                list<<"maxTracks"<<nTrack;
                foreach (QString key, mapTrack.keys()) {
                    QVariant v;
                    v=mapTrack[key];
                    list<<key<<v;
                }
            }

            list<<"&Plot";
        }
        else
        {
            qCritical()<<("file XML corrotto");
            return false;
        }
    }
    qDebug()<<list;
    qDebug()<<"File"<<name<<"correctly loaded";
    emit plotListChanged();

    setPlotSetting(list.toList());
}
