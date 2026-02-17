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
    qDebug() << LOG_PREFIX << "Initial balance (coins):" << QString::fromStdString(res.toCoinsString());
    
    bool isHasDatoshi = false;
    int itemIndex = 0;
    
    for(const auto& item: queueData)
    {       
        if(ticker == item.nativeTiker)
        {
            Dap::Coin feeValue = dap_uint256_scan_uninteger(item.fee.toStdString().data());
            qDebug() << LOG_PREFIX << "     fee (coins):" << QString::fromStdString(feeValue.toCoinsString());
            res = res - feeValue;
            isHasDatoshi = true;
            if(!item.netFee.isEmpty())
            {
                Dap::Coin netFeeValue(item.netFee.toStdString());
                qDebug() << LOG_PREFIX << "     netFee (coins):" << QString::fromStdString(netFeeValue.toCoinsString());
                res = res - netFeeValue;
            }
            qDebug() << LOG_PREFIX << "     balance after fee deduction:" << QString::fromStdString(res.toCoinsString());
        }
        if(ticker == item.ticker)
        {
            qDebug() << LOG_PREFIX << "  -> MATCH: ticker == item.ticker, deducting value";
            Dap::Coin value(item.value.toStdString());
            qDebug() << LOG_PREFIX << "     value (coins):" << QString::fromStdString(value.toCoinsString());
            res = res - value;
            isHasDatoshi = true;
            qDebug() << LOG_PREFIX << "     balance after value deduction:" << QString::fromStdString(res.toCoinsString());
        }
              
        itemIndex++;
    }
    
    if(!isHasDatoshi)
    {
        return false;
    }
    
    availableDatoshi = QString::fromStdString(res.toDatoshiString());
    availableCoins = QString::fromStdString(res.toCoinsString());
    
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
