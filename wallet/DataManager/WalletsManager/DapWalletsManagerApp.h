#pragma once

#include "DapWalletsManagerBase.h"
#include <QTimer>

class DapWalletsManagerApp : public DapWalletsManagerBase
{
    Q_OBJECT
public:
    DapWalletsManagerApp(DapDataManager *dataManager, const QString& priorityPath, const QString &migratePath = "", const QStringList& otherPath = {});

    void updateInfoWallets(const QString &walletName = "") override;
    void cleareData() override;
    void updateData() override;

    void setWalletPaths(const QString& priorityPath, const QString &migratePath, const QStringList& otherPath);
    void startBackgroundUpdate(const QStringList& walletsList) override;
public slots:
    void updateListWallets() override;

protected slots:
    void netListChangedSlot() override;
private slots:
    void clearAndUpdateDataSlot();
    void walletsListReceived(const QVariant &rcvData);
    void rcvWalletInfo(const QVariant &rcvData);
    void rcvWalletAddress(const QVariant &rcvData);


    void requestWalletInfo(const QString &walletName, const QString &walletAddr, const QString &network);
    void requestWalletAddress(const QString& walletName, const QString &path, const QStringList &netList);
    void alarmTimerSlot();

    void updateCurrentWallet();
    void fullUpdate();
private:
    void updateAddressWallets();

    void setIsLoad(CommonWallet::WalletInfo& wallet, bool isLoad);

    void clearRequestData();

    inline void updateWalletModel();
private:
    QTimer* m_walletsListTimer = nullptr;
    QTimer* m_timerUpdateWallet = nullptr;
    QTimer* m_timerAlarmUpdateWallet = nullptr;

    QByteArray m_walletListCash;

    QStringList m_requestInfoWalletsName;
    QStringList m_lastRequestInfoNetworkName;

    bool m_isRequestInfo = false;

    QString m_priorityPath;
    QString m_migratePath;
    QStringList m_otherPaths;

    const int TIME_WALLET_LIST_UPDATE = 3000;
    const int TIME_WALLET_INFO_UPDATE = 30000;
    const int TIME_ALARM_REQUEST = 30000;
};

