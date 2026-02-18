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
    if (!m_queueController) {
        m_queueController = DapTransactionQueueController::getTransactionController();
        qDebug() << "[DapGetWalletInfoQueueCommand] Using singleton queueController:" << (m_queueController ? "OK" : "NULL");
    }
}

bool DapGetWalletInfoQueueCommand::getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                                                       QString& availableDatoshi, QString& availableCoins)
{
    qDebug() << LOG_PREFIX << "=== CALCULATING AVAILABLE BALANCE ===";
    qDebug() << LOG_PREFIX << "walletAddr:" << walletAddr;
    qDebug() << LOG_PREFIX << "ticker:" << ticker;
    qDebug() << LOG_PREFIX << "fullBalance (datoshi):" << datoshi;
    
    if(!m_queueController)
    {
        qWarning() << LOG_PREFIX << "m_queueController is NULL! Returning false";
        return false;
    }
    
    auto queueData = m_queueController->getTransactionsInfo(walletAddr);
    qDebug() << LOG_PREFIX << "Queue operations count:" << queueData.size();

    Dap::Coin res = dap_uint256_scan_uninteger(datoshi.toStdString().data());
    qDebug() << LOG_PREFIX << "Initial balance (coins):" << QString::fromStdString(res.toCoinsString());
    
    bool isHasDatoshi = false;
    int itemIndex = 0;
    
    for(const auto& item: queueData)
    {
        qDebug() << LOG_PREFIX << "Processing queue item[" << itemIndex << "]:";
        qDebug() << LOG_PREFIX << "  item.ticker:" << item.ticker;
        qDebug() << LOG_PREFIX << "  item.nativeTiker:" << item.nativeTiker;
        qDebug() << LOG_PREFIX << "  item.value:" << item.value;
        qDebug() << LOG_PREFIX << "  item.fee:" << item.fee;
        qDebug() << LOG_PREFIX << "  item.netFee:" << item.netFee;
        
        if(ticker == QString::fromStdString(item.nativeTiker))
        {
            qDebug() << LOG_PREFIX << "  -> MATCH: ticker == nativeTiker, deducting fees";
            Dap::Coin feeValue = dap_uint256_scan_uninteger(item.fee.data());
            qDebug() << LOG_PREFIX << "     fee (coins):" << QString::fromStdString(feeValue.toCoinsString());
            res = res - feeValue;
            isHasDatoshi = true;
            if(!item.netFee.empty())
            {
                Dap::Coin netFeeValue(item.netFee);
                qDebug() << LOG_PREFIX << "     netFee (coins):" << QString::fromStdString(netFeeValue.toCoinsString());
                res = res - netFeeValue;
            }
            qDebug() << LOG_PREFIX << "     balance after fee deduction:" << QString::fromStdString(res.toCoinsString());
        }
        if(ticker == QString::fromStdString(item.ticker))
        {
            qDebug() << LOG_PREFIX << "  -> MATCH: ticker == item.ticker, deducting value";
            Dap::Coin value(item.value);
            qDebug() << LOG_PREFIX << "     value (coins):" << QString::fromStdString(value.toCoinsString());
            res = res - value;
            isHasDatoshi = true;
            qDebug() << LOG_PREFIX << "     balance after value deduction:" << QString::fromStdString(res.toCoinsString());
        }
        
        if(ticker != QString::fromStdString(item.nativeTiker) && ticker != QString::fromStdString(item.ticker))
        {
            qDebug() << LOG_PREFIX << "  -> NO MATCH for ticker:" << ticker;
        }
        
        itemIndex++;
    }
    
    qDebug() << LOG_PREFIX << "isHasDatoshi (found matching operations):" << isHasDatoshi;
    
    if(!isHasDatoshi)
    {
        qDebug() << LOG_PREFIX << "No matching operations found, returning FALSE (no availableBalance to show)";
        return false;
    }
    
    availableDatoshi = QString::fromStdString(res.toDatoshiString());
    availableCoins = QString::fromStdString(res.toCoinsString());
    
    qDebug() << LOG_PREFIX << "=== RESULT ===";
    qDebug() << LOG_PREFIX << "availableCoins:" << availableCoins;
    qDebug() << LOG_PREFIX << "availableDatoshi:" << availableDatoshi;
    qDebug() << LOG_PREFIX << "Returning TRUE";
    
    return true;
}

QString DapGetWalletInfoQueueCommand::getWalletPath(const QString& walletName)
{
    auto* router = CommandRouter::instance();
    if (!router || !router->isInitialized())
    {
        qWarning() << "[DapGetWalletInfoQueueCommand] CommandRouter not initialized for getWalletPath";
        return QString();
    }
    
    auto* wm = router->dataManager()->getWalletManager();
    if (!wm)
    {
        return QString();
    }
    
    const auto& walletsInfo = wm->getWalletsInfo();
    if (!walletsInfo.contains(walletName))
    {
        return QString();
    }
    
    return walletsInfo.value(walletName).path;
}

bool DapGetWalletInfoQueueCommand::isNodeWallet(const QString& walletName)
{
    auto* router = CommandRouter::instance();
    if (!router || !router->isInitialized())
    {
        qWarning() << "[DapGetWalletInfoQueueCommand] CommandRouter not initialized for isNodeWallet";
        return false;
    }
    
    auto* wm = router->dataManager()->getWalletManager();
    if (!wm)
    {
        return false;
    }
    
    const auto& walletsInfo = wm->getWalletsInfo();
    if (!walletsInfo.contains(walletName))
    {
        return false;
    }
    
    return walletsInfo.value(walletName).isNodeWallet;
}

REGISTER_COMMAND_READ(DapGetWalletInfoQueueCommand, "wallet")
