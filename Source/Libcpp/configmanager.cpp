#include "configmanager.h"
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
    QXmlStreamReader xml;
    QFile f;
    QString name=m_fileName.remove("file://");
    f.setFileName(name);
    m_plotList.clear();

    QVector<QVariant> list;
    QMap<QString,QVariantList> map;

    list.append("$Plot");

    if(f.open(QIODevice::ReadOnly))
    {
        xml.setDevice(&f);
        while(!xml.atEnd() &&  !xml.hasError()) {
            /* Read next element.*/
            QXmlStreamReader::TokenType token = xml.readNext();
            /* If token is just StartDocument, we'll go to next.*/
            if(token == QXmlStreamReader::StartDocument)continue;
            /* If token is StartElement, we'll see if we can read it.*/
            if(token == QXmlStreamReader::StartElement) {
                QString n=xml.name().toString();

                if(n=="Graph"&&map.size()>1)
                {
                    QStringList roles=map.keys();
                    for(int m=0;m<map.size();m++)
                    {
                        list.append(roles[m]);
                        if(map[roles[m]].size()==1)
                            list.append(map[roles[m]][0]);
                        else
                            list.append(map[roles[m]]);
                    }
                    map.clear();
                    list.append("&Plot");
                    list.append("$Plot");
                }

                QXmlStreamAttributes attributes=xml.attributes();
                for(int i=0;i<attributes.length();i++)
                {

                    QVariant p,v;
                    p=xml.attributes().at(i).name().toString();
                    v=xml.attributes().at(i).value().toString();
                    if(p=="name")
                        m_plotList.append(v.toString());
                    map[p.toString()].append(v);
                }
            }
        }
        f.close();
    }

    QStringList roles=map.keys();
    for(int m=0;m<map.size();m++)
    {
        list.append(roles[m]);
        if(map[roles[m]].size()==1)
            list.append(map[roles[m]][0]);
        else
            list.append(map[roles[m]]);
    }
    list.append("&Plot");

    setPlotSetting(list.toList());
}
