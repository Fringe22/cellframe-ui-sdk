#pragma once

#include "DapWalletsManagerBase.h"
#include <QTimer>

class DapWalletsManagerNode : public DapWalletsManagerBase
{
    Q_OBJECT
public:
    DapWalletsManagerNode(DapDataManager *dataManager);

    void cleareData() override;
    void updateData() override;

public slots:
    void updateListWallets() override;

protected:
    void initManager() override;
    void clearRequestData() override;
protected slots:
    void netListChangedSlot() override;
    void requestWalletInfo(const QString &walletName, const QString &network) override;
private slots:
    void walletsListReceived(const QVariant &rcvData);
    void rcvWalletInfo(const QVariant &rcvData);

private:
    inline bool updateWalletModel();
private:
    QTimer* m_walletsListTimer = nullptr;

    QTimer* m_timerFeeUpdateWallet = nullptr;

    QByteArray m_walletListCash;
};

