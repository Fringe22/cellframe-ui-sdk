#include "DapWalletsManagerBase.h"
#include "DapTransactionQueueController.h"

DapWalletsManagerBase::DapWalletsManagerBase(DapDataManager *dataManager)
    : DapAbstractDataManager(dataManager)
{
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    if(controller)
    {
            connect(controller, &DapTransactionQueueController::queueUpdated, this, [this]
            {
                updateInfoWallets(m_priorityWallet);
            });
    }
}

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

QStringList DapWalletsManagerBase::getActiveWalletList()
{
    QStringList walletList = m_walletsInfo.keys();

    auto iterator = walletList.begin();
    while (iterator != walletList.end()) {
        if (m_walletsInfo.value(*iterator).status == Dap::WalletStatus::NON_ACTIVE_KEY)
        {
            iterator = walletList.erase(iterator);
        }
        else
        {
            ++iterator;
        }
    }
    return walletList;
}
