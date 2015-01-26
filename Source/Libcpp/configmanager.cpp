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
    QString name;
    name=m_fileName;
    if(m_fileName.contains("file:///"))
        name=name.remove("file:///");

    f.setFileName(name);
    m_plotList.clear();
    int repeat=1;
    QVector<QVariant> list;
    QMap<QString,QVariantList> map;

    list.append("$Plot");

    if(f.open(QIODevice::ReadOnly))
    {
        qDebug()<<"Carico file configurazione plot da: "<<name;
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
                    for(int rep=0;rep<repeat;rep++)
                    {
                        for(int m=0;m<map.size();m++)
                        {
                            list.append(roles[m]);
                            if(rep!=0 && roles[m]=="name")
                            {
                                if(map[roles[m]].size()==1)
                                {
                                QVariant nn=map[roles[m]][0];
                                QString ss=nn.toString();
                                ss.append("-"+QString::number(rep));
                                list.append(ss);
                                }
                            }
                            else
                            {
                            if(map[roles[m]].size()==1)
                                list.append(map[roles[m]][0]);
                            else
                                list.append(map[roles[m]]);
                            }
                        }
                        list.append("&Plot");
                        list.append("$Plot");
                    }
                    repeat=1;
                    map.clear();
                }

                QXmlStreamAttributes attributes=xml.attributes();
                for(int i=0;i<attributes.length();i++)
                {
                    QVariant p,v;
                    p=xml.attributes().at(i).name().toString();
                    v=xml.attributes().at(i).value().toString();
                    if(p=="name")
                        m_plotList.append(v.toString());

                    if(p=="repeat")
                    {
                        repeat=v.toInt();
                        QString lastName=m_plotList.last();
                        for(int rep=1;rep<repeat;rep++)
                            m_plotList.append(lastName+"_"+QString::number(rep));

                    }
                    else
                        map[p.toString()].append(v);
                }
            }
        }
        f.close();
    }
    emit plotListChanged();
    QStringList roles=map.keys();
    for(int rep=0;rep<repeat;rep++)
    {
        for(int m=0;m<map.size();m++)
        {
            list.append(roles[m]);
            if(rep!=0 && roles[m]=="name")
            {
                if(map[roles[m]].size()==1)
                {
                QVariant nn=map[roles[m]][0];
                QString ss=nn.toString();
                ss.append("_"+QString::number(rep));
                list.append(ss);
                }
            }
            else
            {
            if(map[roles[m]].size()==1)
                list.append(map[roles[m]][0]);
            else
                list.append(map[roles[m]]);
            }
        }
        list.append("&Plot");
        if(rep<repeat-1)
            list.append("$Plot");
    }
    setPlotSetting(list.toList());
}
