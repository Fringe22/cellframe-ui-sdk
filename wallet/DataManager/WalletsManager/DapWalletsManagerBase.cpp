#include "DapWalletsManagerBase.h"

DapWalletsManagerBase::DapWalletsManagerBase(DapServiceControllerBase *serviceController)
    : DapAbstractDataManager(serviceController)
{}

void DapWalletsManagerBase::setCurrentWallet(const QPair<int,QString>& wallet)
{
    if(m_currentWallet == wallet)
    {
        return;
    }
    m_currentWallet = wallet;
    currentWalletChangedSlot();
    emit currentWalletChanged();
}

void DapWalletsManagerBase::setCurrentNetwork(const QString &network)
{
    if(m_currentNetwork == network)
    {
        return;
    }
    m_currentNetwork = network;
    currentNetworkChangedSlot();
    emit currentNetworkChanged();
}

const void DapWalletsManagerBase::removeWallet(const QString &walletName)
{
    if(m_walletsInfo.contains(walletName))
    {
        m_walletsInfo.remove(walletName);
    }
}
