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
signals:
    void deleteNetworksSignal(const QStringList& list);
    void networkListChanged();

    void updateNetworkInfoSignal(const NetworkInfo& info);

    void sigUpdateItemNetLoad();
    void isConnectedChanged(bool isConnected);

protected:
    void setNetList(const QStringList& list);
    void netListClear();
protected:
    QMap<QString, NetworkLoadProgress> m_netsLoadProgress;

private:
    QStringList m_netList = QStringList();


};

