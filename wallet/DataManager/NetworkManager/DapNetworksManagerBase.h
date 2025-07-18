#pragma once

#include "DataManager/DapAbstractDataManager.h"
#include "DapNetworksTypes.h"
#include <QMap>

class DapNetworksManagerBase : public DapAbstractDataManager
{
    Q_OBJECT
public:
    DapNetworksManagerBase(DapDataManager *dataManager);
    virtual void netListClearAndUpdate() {}
    const QStringList& getNetworkList() const { return m_netList; }
    const QMap<QString, NetworkLoadProgress>& getNetworkLoadProgress() const {return m_netsLoadProgress; }
    const QList<NetworkInfo>& getNetsInfo() const { return m_netsInfo; }
signals:
    void deleteNetworksSignal(const QStringList& list);
    void networkListChanged();

    void updateNetworkInfoSignal(const NetworkInfo& info);

    void sigUpdateItemNetLoad();
    void isConnectedChanged(bool isConnected);

protected:
    void updateNetsInfo(const NetworkInfo &info);

protected:
    QStringList m_netList = QStringList();

    QMap<QString, NetworkLoadProgress> m_netsLoadProgress;
    QList<NetworkInfo> m_netsInfo = {};
    void setNetList(const QStringList& list);
    void netListClear();

private:
    QStringList m_netList = QStringList();


};

