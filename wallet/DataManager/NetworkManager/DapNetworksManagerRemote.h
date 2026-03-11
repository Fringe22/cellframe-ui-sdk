#pragma once

#include "DapNetworksManagerBase.h"
#include <QTimer>
#include "DapCommonMethods.h"

class DapNetworksManagerRemote : public DapNetworksManagerBase
{
    Q_OBJECT
public:
    DapNetworksManagerRemote(DapDataManager *dataManager);
    ~DapNetworksManagerRemote();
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
    void onRequestTimeout();
private:

    void requestNetworskInfo();
    /// Update connection state and emit isConnectedChanged when it changes.
    void setRemoteConnected(bool connected);

private:
    QTimer* m_netListTimer = nullptr;
    QTimer* m_requestTimeoutTimer = nullptr;  // Timeout for pending request
    bool isSendRequest{false};
    bool m_isConnected{false};  // Track remote node reachability
    bool m_forceNextUpdate{false};  // Force next networkListRespond to process even if list unchanged
    int m_retryCount{0};
    static constexpr int MAX_RETRY_COUNT = 3;
    static constexpr int REQUEST_TIMEOUT_MS = 15000;  // 15 seconds
    static constexpr int RETRY_INTERVAL_MS = 2000;    // 2 seconds between retries

    QMap<QString, NetworkInfo> m_newtworksInfo;

};

