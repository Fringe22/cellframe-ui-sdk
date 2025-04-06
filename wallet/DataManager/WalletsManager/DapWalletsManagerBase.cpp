#include "DapWalletsManagerBase.h"

DapWalletsManagerBase::DapWalletsManagerBase(DapServiceControllerBase *serviceController)
    : DapAbstractDataManager(serviceController)
{}

void DapWalletsManagerBase::sendWalletListChanged()
{
    if(!m_isFirstRespond)
    {
        m_isFirstRespond = true;
        emit firstWalletListRespond();
    }

    emit walletListChanged();
}
