#pragma once

#include "DataManager/DapAbstractDataManager.h"
#include "DataManager/WalletInfo.h"

class DapFeeManagerBase : public DapAbstractDataManager
{
    Q_OBJECT
public:
    DapFeeManagerBase(DapDataManager *dataManager);

    const CommonWallet::FeeInfo &getFee(const QString &network);
    bool isFeeEmpty();
    bool isFeeNetEmpty(const QString &net);

    void clearAndUpdateFee();

    // New method for requesting fee for specific network
    void requestFeeForNetwork(const QString &network);

signals:
    void feeUpdated(const QString &network);
protected slots:
    virtual void updateFee() {}

protected:
    QMap<QString, CommonWallet::FeeInfo> m_feeInfo;
};
