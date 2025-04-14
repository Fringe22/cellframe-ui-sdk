#include "DapWalletsManagerBase.h"

DapWalletsManagerBase::DapWalletsManagerBase(DapServiceControllerBase *serviceController)
    : DapAbstractDataManager(serviceController)
{}

void DapWalletsManagerBase::sendWalletListChanged()
{
    emit listWalletChanged();
}

void DapWalletsManagerBase::sendIsFirstUpdate()
{
    if(!m_isFirstRespond)
    {
        m_isFirstRespond = true;
        emit firstWalletListRespond();
    }
}
