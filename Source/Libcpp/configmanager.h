#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QObject>
#include <QVariantList>

class ConfigManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString fileName READ fileName WRITE setFileName NOTIFY fileNameChanged)
    Q_PROPERTY(QVariantList plotSetting READ plotSetting WRITE setPlotSetting NOTIFY plotSettingChanged)
    Q_PROPERTY(QStringList plotList READ plotList NOTIFY plotListChanged)
public:
    explicit ConfigManager(QObject *parent = 0);

    void setFileName(QString __name);
    QString fileName(){return m_fileName;}

    QStringList plotList(){return m_plotList;}

    void setPlotSetting(QVariantList __plotSetting);
    QVariantList plotSetting(){return m_plotSetting;}

signals:
    void fileNameChanged();
    void plotSettingChanged();
    void plotListChanged();
public slots:
    void read();
private:
    QString m_fileName;
    QVariantList m_plotSetting;
    //lista dei plot che devo graficare
    QStringList m_plotList;
};

#endif // CONFIGMANAGER_H
