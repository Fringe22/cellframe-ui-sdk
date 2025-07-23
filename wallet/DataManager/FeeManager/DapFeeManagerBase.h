#pragma once

#include "DataManager/DapAbstractDataManager.h"
#include "DataManager/WalletInfo.h"

class DapFeeManagerBase : public DapAbstractDataManager
{
    Q_OBJECT
public:
    DapFeeManagerBase(DapDataManager *dataManager);

    const CommonWallet::FeeInfo& getFee(const QString& network);
    bool isFeeEmpty() { return m_feeInfo.isEmpty(); }

    void clearAndUpdateFee();
signals:
    void feeUpdated(const QString& network);
protected slots:
    virtual void updateFee() {}
protected:
    QMap<QString, CommonWallet::FeeInfo> m_feeInfo;
};

