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

    void requestWalletAddress(const QString& walletName, const QString &path, const QStringList &netList);
    void alarmTimerSlot();

private:
    void updateAddressWallets();

    void setIsLoad(CommonWallet::WalletInfo& wallet, bool isLoad);

    inline void updateWalletModel();
    bool areAllActiveWalletsAddressesLoaded() const;
private:
    QTimer* m_walletsListTimer = nullptr;

    QTimer* m_timerAlarmUpdateWallet = nullptr;

    QByteArray m_walletListCash;

    QString m_priorityPath;
    QString m_migratePath;
    QStringList m_otherPaths;

    const int TIME_ALARM_REQUEST = 30000;
    
    bool m_isSingleInfoUpdateAddressPhase = false;
    
    // Track wallets with pending address requests to prevent duplicate requests
    QSet<QString> m_pendingAddressRequests;
};

