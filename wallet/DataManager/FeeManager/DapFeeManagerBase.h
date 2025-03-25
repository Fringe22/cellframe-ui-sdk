#pragma once

#include "DataManager/DapAbstractDataManager.h"
#include "DataManager/WalletInfo.h"

class DapFeeManagerBase : public DapAbstractDataManager
{
    Q_OBJECT
public:
    DapFeeManagerBase(DapServiceControllerBase *serviceController);

    const CommonWallet::FeeInfo& getFee(const QString& network);
    bool isFeeEmpty() { return m_feeInfo.isEmpty(); }
signals:
    void feeUpdated(const QString& network);
protected:
    QMap<QString, CommonWallet::FeeInfo> m_feeInfo;
};

