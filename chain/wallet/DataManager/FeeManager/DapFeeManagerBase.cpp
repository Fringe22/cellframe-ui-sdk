#include "DapFeeManagerBase.h"

DapFeeManagerBase::DapFeeManagerBase(DapServiceController *serviceController)
    : DapAbstractDataManager(serviceController)
{

}

const CommonWallet::FeeInfo& DapFeeManagerBase::getFee(const QString& network)
{
    return m_feeInfo[network];
}
