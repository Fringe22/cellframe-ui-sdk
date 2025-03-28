#include "DapFeeManagerBase.h"

DapFeeManagerBase::DapFeeManagerBase(DapServiceControllerBase *serviceController)
    : DapAbstractDataManager(serviceController)
{

}

const CommonWallet::FeeInfo& DapFeeManagerBase::getFee(const QString& network)
{
    return m_feeInfo[network];
}
