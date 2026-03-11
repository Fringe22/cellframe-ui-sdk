#pragma once

#include "DapWalletsManagerBase.h"
#include <QTimer>
#include <QSet>

class DapWalletsManagerApp : public DapWalletsManagerBase
{
    Q_OBJECT
public:
    DapWalletsManagerApp(DapDataManager *dataManager, const QString& priorityPath, const QString &migratePath = "", const QStringList& otherPath = {});

    /**
     * @brief Start wallet polling. Call after system is Ready.
     */
    void startPolling();
    
    void cleareData() override;
    void updateData() override;

    void setWalletPaths(const QString& priorityPath, const QString &migratePath, const QStringList& otherPath);

    void updateAllWalletsInfo() override;

    void removeWallet(const QVariantMap& walletList);

signals:
    void walletRemoved(const QVariant& result);

public slots:
    void updateListWallets() override;

protected slots:
    void netListChangedSlot() override;

    void requestWalletInfo(const QString &walletName, const QString &network) override;
protected:
    void clearRequestData() override;
    void walletsUpdated() override;
private slots:
    void clearAndUpdateDataSlot();
    void walletsListReceived(const QVariant &rcvData);
    void rcvWalletInfo(const QVariant &rcvData);
    void rcvWalletAddress(const QVariant &rcvData);
    void rcvRemoveWallet(const QVariant &rcvData);

    void requestWalletAddress(const QString& walletName, const QString &path, const QStringList &netList);
    void alarmTimerSlot();

private:
    void updateAddressWallets();

    void setIsLoad(CommonWallet::WalletInfo& wallet, bool isLoad);

    inline void updateWalletModel();
    bool areAllActiveWalletsAddressesLoaded() const;

    void executePendingRemove();
    void checkAndExecutePendingRemove();
private:
    QTimer* m_walletsListTimer = nullptr;

    QTimer* m_timerAlarmUpdateWallet = nullptr;

    QByteArray m_walletListCash;

    QString m_priorityPath;
    QString m_migratePath;
    QStringList m_otherPaths;

    const int TIME_ALARM_REQUEST = 30000;
    
    bool m_isSingleInfoUpdateAddressPhase = false;

    // Flags indicating that an async operation is currently in-flight.
    // Used to defer wallet removal until all file I/O is complete.
    // The wallet list is polled on a timer; address requests are triggered
    // only when wallets without addresses appear. Both paths are guarded
    // to ensure at most one request of each type is active at a time.
    bool m_isWalletListUpdateInProgress = false;
    bool m_isAddressRequestInProgress = false;
    QVariantMap m_pendingRemoveWalletList;
    bool m_hasPendingRemove = false;

    
    // Track wallets with pending address requests to prevent duplicate requests
    QSet<QString> m_pendingAddressRequests;
};

