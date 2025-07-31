#include "DapFeeManagerBase.h"
#include <QMetaObject>

DapFeeManagerBase::DapFeeManagerBase(DapDataManager *dataManager)
    : DapAbstractDataManager(dataManager)
{
}

const CommonWallet::FeeInfo &DapFeeManagerBase::getFee(const QString &network)
{
    return m_feeInfo[network];
}

bool DapFeeManagerBase::isFeeEmpty()
{
    return m_feeInfo.isEmpty();
}

bool DapFeeManagerBase::isFeeNetEmpty(const QString &net)
{
    if (isFeeEmpty())
        return true;

    if (m_feeInfo[net].netFee.isEmpty() || m_feeInfo[net].validatorFee.isEmpty())
        return true;

    return false;
}

void DapFeeManagerBase::clearAndUpdateFee()
{
    m_feeInfo.clear();
    updateFee();
}

void DapFeeManagerBase::requestFeeForNetwork(const QString &network)
{
    // Call private requestFee method in derived class using Qt meta-object system
    QMetaObject::invokeMethod(this, "requestFee", Qt::QueuedConnection,
                              Q_ARG(QString, network));
}
