#ifndef DAPNETWORKSLIST_H
#define DAPNETWORKSLIST_H

#include <QObject>
#include <QList>
class DapNetwork;
class DapNetworksList : public QObject
{
    Q_OBJECT
    QList<DapNetwork*> m_list;
public:
    explicit DapNetworksList(QObject *parent = nullptr);
    DapNetwork * addIfNotExist(const QString& a_name);
signals:
    void networkAdded(DapNetwork* a_network);
public slots:
    void fill(const QVariant& networkList);
    void setNetworkProperties(const QVariantMap& a_networkProps);
};

#endif // DAPNETWORKSLIST_H
