#include "DapFeeManagerBase.h"

DapFeeManagerBase::DapFeeManagerBase(DapDataManager *dataManager)
    : DapAbstractDataManager(dataManager)
{

}

const CommonWallet::FeeInfo& DapFeeManagerBase::getFee(const QString& network)
{
    return m_feeInfo[network];
}
