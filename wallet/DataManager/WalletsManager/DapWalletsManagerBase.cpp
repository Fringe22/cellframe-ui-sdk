#include "DapWalletsManagerBase.h"
#include "TransactionQueue/DapTransactionQueueController.h"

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
