#include "DapGetWalletInfoQueueCommand.h"
#include "DapCoin.h"
#include "Factory/CommandRegistration.h"
#include "TransactionModule/CommandRouter.h"
#include "DataManager/WalletsManager/DapWalletsManager.h"
#include "DataManager/DapDataManager.h"
#include <QDebug>

#define LOG_PREFIX "[Queue] [getAvailableBalance]"

DapGetWalletInfoQueueCommand::DapGetWalletInfoQueueCommand(const QString &asServicename, QObject *queueController, QObject *parent)
    : DapGetWalletInfoCommand(asServicename, parent)
    , m_queueController(qobject_cast<DapTransactionQueueController*>(queueController))
{
    // If queueController not passed via helper, use singleton
    if(!m_queueController)
    {
        m_queueController = DapTransactionQueueController::getTransactionController();
        qDebug() << "[DapGetWalletInfoQueueCommand] Using singleton queueController:" << (m_queueController ? "OK" : "NULL");
    }
}

bool DapGetWalletInfoQueueCommand::getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                                                       QString& availableDatoshi, QString& availableCoins)
{   
    if(!m_queueController)
    {
        qWarning() << LOG_PREFIX << "m_queueController is NULL! Returning false";
        return false;
    }
    
    auto queueData = m_queueController->getTransactionsInfo(walletAddr);

    Dap::Coin res = dap_uint256_scan_uninteger(datoshi.toStdString().data());
    
    bool isHasDatoshi = false;
    int itemIndex = 0;
    
    for(const auto& item: queueData)
    {       
        if(ticker == item.nativeTiker)
        {
            Dap::Coin feeValue = dap_uint256_scan_uninteger(item.fee.toStdString().data());
            res = res - feeValue;
            isHasDatoshi = true;
            if(!item.netFee.isEmpty())
            {
                Dap::Coin netFeeValue = item.netFee;
                res = res - netFeeValue;
            }
        }
        if(ticker == item.ticker)
        {
            Dap::Coin value = item.value;
            res = res - value;
            isHasDatoshi = true;
        }
              
        itemIndex++;
    }
    
    if(!isHasDatoshi)
    {
        return false;
    }
    
    availableDatoshi = res.toDatoshiString();
    availableCoins = res.toCoinsString();
    
    return true;
}

QString DapGetWalletInfoQueueCommand::getWalletPath(const QString& walletName)
{
    auto* router = CommandRouter::instance();
    if(!router || !router->isInitialized())
    {
        qWarning() << "[DapGetWalletInfoQueueCommand] CommandRouter not initialized for getWalletPath";
        return QString();
    }
    
    auto* wm = router->dataManager()->getWalletManager();
    if(!wm)
    {
        return QString();
    }
    
    const auto& walletsInfo = wm->getWalletsInfo();
    if(!walletsInfo.contains(walletName))
    {
        return QString();
    }
    
    return walletsInfo.value(walletName).path;
}

bool DapGetWalletInfoQueueCommand::isNodeWallet(const QString& walletName)
{
    auto* router = CommandRouter::instance();
    if(!router || !router->isInitialized())
    {
        qWarning() << "[DapGetWalletInfoQueueCommand] CommandRouter not initialized for isNodeWallet";
        return false;
    }
    
    auto* wm = router->dataManager()->getWalletManager();
    if(!wm)
    {
        return false;
    }
    
    const auto& walletsInfo = wm->getWalletsInfo();
    if(!walletsInfo.contains(walletName))
    {
        return false;
    }
    
    return walletsInfo.value(walletName).isNodeWallet;
}

REGISTER_COMMAND_READ(DapGetWalletInfoQueueCommand, "wallet")
