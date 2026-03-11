#pragma once

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTimer>
#include "Helpers/CommandKeys.h"
#include "Helpers/DapCommonMethods.h"
#include "DataManager/DapAbstractDataManager.h"
#include "DataManager/WalletInfo.h"
class DapWalletsManagerBase : public DapAbstractDataManager
{
    Q_OBJECT
public:
    enum UpdateType
    {
        SINGLE = 0,
        All,
        SINGLE_INFO_UPDATE
    };

    DapWalletsManagerBase(DapDataManager *dataManager);
     
    void setCurrentNetwork(const QString& network);

    virtual void startRequest() {};
    const QMap<QString, CommonWallet::WalletInfo>& getWalletsInfo() const {return m_walletsInfo; }
    const QVariantList& getDuplicateWallets() const {return m_duplicateWallets; }

    virtual void updateInfoWallets(const QString &walletName = "");
    virtual void updateAllWalletsInfo();

    const QString& getWalletPriority() const { return m_priorityWallet; }
    void cleareWalletPriority() { m_priorityWallet.clear(); }
    bool isFirstRespond() { return m_isFirstRespond; }
    bool isBusy() const { return m_isRequestInfo || !m_lastRequestInfoNetworkName.isEmpty(); }

    UpdateType getUpdateType() const { return m_updateType; }
    
    /**
     * @brief Check if wallet update is in progress
     * @return true if update is pending, false otherwise
     */
    bool isUpdatePending() const { return m_updatePending; }

    void startBackgroundUpdate();
    void stopBackgroundUpdate();
    void setBackgroundUpdateKey();

    void setAuthtorizedList(QStringList list);

    /// Stale data threshold for wallet network info (ms)
    static constexpr int TIME_WALLET_INFO_UPDATE = 30000;
    static constexpr int TIME_WALLET_LIST_UPDATE = 10000;
    static constexpr int FULL_TIMEOUT_UPDATE = 300000;

public slots:
    virtual void updateListWallets() {}

signals:
    void walletInfoChanged(const CommonWallet::WalletInfo& info, const QString& networkName = "");
    void walletInfoUpdated(const QString& walletName);

    void listWalletChanged();
    void firstWalletListRespond();
    void walletStatusChanged(const QString& wallet);
    void allWalletsInfoUpdated();
protected slots:
    void fullUpdate();
    void updateCurrentWallet();
    void netListChangedSlot() override;
protected:
    void sendWalletListChanged();
    void sendIsFirstUpdate();

    const QStringList getActiveWalletList() const;
    virtual void clearRequestData() {}
    virtual void walletsUpdated();
    virtual void requestWalletInfo(const QString &walletName, const QString &network) {}
protected:
    QTimer* m_fullUpdateTimer = nullptr;
    QTimer* m_timerUpdateWallet = nullptr;
    QMap<QString, CommonWallet::WalletInfo> m_walletsInfo;
    QStringList m_requestInfoWalletsName = {};
    QStringList m_lastRequestInfoNetworkName = {};

    QStringList m_authtorizedList = {};

    QVariantList m_duplicateWallets;
    QString m_priorityWallet = "";

    bool m_isFirstRespond = false;
    bool m_isRequestInfo = false;

    UpdateType m_updateType = UpdateType::SINGLE;
    
    // Flag to track if update is in progress
    bool m_updatePending = false;

    virtual void rcvWalletInfoBase(const QVariant &rcvData);
};

