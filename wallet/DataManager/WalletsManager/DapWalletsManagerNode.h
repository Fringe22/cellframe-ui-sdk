#pragma once

#include "DapWalletsManagerBase.h"
#include <QTimer>

class DapWalletsManagerNode : public DapWalletsManagerBase
{
    Q_OBJECT
public:
    DapWalletsManagerNode(DapDataManager *dataManager);

    // void updateWalletList() override;

    void updateInfoWallets(const QString &walletName = "") override;
    void cleareData() override;
    void updateData() override;
public slots:
    void updateListWallets() override;

protected:
    void initManager() override;

protected slots:
    void netListChangedSlot() override;
private slots:
    void walletsListReceived(const QVariant &rcvData);
    void rcvWalletInfo(const QVariant &rcvData);

    void requestWalletInfo(const QString &walletName, const QString &network);

    void updateCurrentWallet();
private:
    inline bool updateWalletModel();
private:
    QTimer* m_walletsListTimer = nullptr;
    QTimer* m_timerUpdateWallet = nullptr;
    QTimer* m_timerFeeUpdateWallet = nullptr;

    QByteArray m_walletListCash;

    // QStringList m_requestInfoWallets = {};
    QStringList m_lastRequestInfoNetworkName = {};
    bool m_isRequestInfo = false;

    const int TIME_WALLET_LIST_UPDATE = 3000;
    const int TIME_WALLET_INFO_UPDATE = 30000;
};

