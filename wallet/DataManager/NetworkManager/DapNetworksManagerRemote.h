#pragma once

#include "DapNetworksManagerBase.h"
#include <QTimer>
#include "DapCommonMethods.h"

class DapNetworksManagerRemote : public DapNetworksManagerBase
{
    Q_OBJECT
public:
    DapNetworksManagerRemote(DapDataManager *dataManager);
    
    /**
     * @brief Start network polling. Call after system is Ready.
     */
    void startPolling();
    
    void netListClearAndUpdate() override;
private slots:
    void clearAndUpdateDataSlot();
    void networkListRespond(const QVariant &rcvData);
    void networksStatesRespond(const QVariant &rcvData);
    void requestNetworkList();
private:

    void requestNetworskInfo();

private:
    QTimer* m_netListTimer = nullptr;
    bool isSendRequest{false};

    QMap<QString, NetworkInfo> m_newtworksInfo;

};

