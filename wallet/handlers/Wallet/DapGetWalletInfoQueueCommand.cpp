#include "DapGetWalletInfoQueueCommand.h"
#include "DapCoin.h"
#include <QString>
#include "TransactionModule/CommandRouter.h"
#include "DataManager/WalletsManager/DapWalletsManager.h"
#include "DataManager/DapDataManager.h"
#include "DapTransactionQueueController.h"
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetWalletInfoQueueCommand"
#define LOG_PREFIX "[Queue] [getAvailableBalance]"

DapGetWalletInfoQueueCommand::DapGetWalletInfoQueueCommand(const std::string& name)
    : DapGetWalletInfoCommand(name)
{
}

DapJsonValue DapGetWalletInfoQueueCommand::executeCommand(const DapJsonObject& params)
{
    return DapGetWalletInfoCommand::executeCommand(params);
}

bool DapGetWalletInfoQueueCommand::getAvailableBalance(const std::string& walletAddr, const std::string& datoshi, const std::string& ticker,
                                                       std::string& availableDatoshi, std::string& availableCoins)
{
    auto* controller = DapTransactionQueueController::getTransactionController();
    if(!controller)
    {
        dapWarning() << LOG_PREFIX << "m_queueController is NULL! Returning false";
        return false;
    }

    auto queueData = controller->getTransactionsInfo(QString::fromStdString(walletAddr));

    Dap::Coin res = dap_uint256_scan_uninteger(datoshi.data());
    dapDebug() << LOG_PREFIX << "Initial balance (coins):" << res.toCoinsString();

    bool isHasDatoshi = false;
    int itemIndex = 0;

    for(const auto& item : queueData)
    {
        dapDebug() << LOG_PREFIX << "Processing queue item[" << itemIndex << "]: ticker:" << item.ticker
                   << "nativeTiker:" << item.nativeTiker << "value:" << item.value << "fee:" << item.fee << "netFee:" << item.netFee;

        if(ticker == item.nativeTiker)
        {
            Dap::Coin feeValue = dap_uint256_scan_uninteger(item.fee.data());
            res = res - feeValue;
            isHasDatoshi = true;
            if(!item.netFee.empty())
            {
                Dap::Coin netFeeValue(item.netFee);
                res = res - netFeeValue;
            }
        }
        if(ticker == QString::fromStdString(item.ticker))
        {
            Dap::Coin value(item.value);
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

std::string DapGetWalletInfoQueueCommand::getWalletPath(const std::string& walletName)
{
    auto* router = CommandRouter::instance();
    if(!router || !router->isInitialized())
    {
        dapWarning() << "[DapGetWalletInfoQueueCommand] CommandRouter not initialized for getWalletPath";
        return std::string();
    }

    auto* wm = router->dataManager()->getWalletManager();
    if(!wm)
    {
        return std::string();
    }

    const auto& walletsInfo = wm->getWalletsInfo();
    if(!walletsInfo.contains(QString::fromStdString(walletName)))
    {
        return std::string();
    }

    return walletsInfo.value(QString::fromStdString(walletName)).path.toStdString();
}

bool DapGetWalletInfoQueueCommand::isNodeWallet(const std::string& walletName)
{
    auto* router = CommandRouter::instance();
    if(!router || !router->isInitialized())
    {
        dapWarning() << "[DapGetWalletInfoQueueCommand] CommandRouter not initialized for isNodeWallet";
        return false;
    }

    auto* wm = router->dataManager()->getWalletManager();
    if(!wm)
    {
        return false;
    }

    const auto& walletsInfo = wm->getWalletsInfo();
    if(!walletsInfo.contains(QString::fromStdString(walletName)))
    {
        return false;
    }

    return walletsInfo.value(QString::fromStdString(walletName)).isNodeWallet;
}
