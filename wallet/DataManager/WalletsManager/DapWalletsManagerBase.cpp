#include "DapWalletsManagerBase.h"

DapWalletsManagerBase::DapWalletsManagerBase(DapDataManager *dataManager)
    : DapAbstractDataManager(dataManager)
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
