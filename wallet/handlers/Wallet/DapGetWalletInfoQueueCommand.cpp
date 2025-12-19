#include "DapGetWalletInfoQueueCommand.h"
#include "DapCoin.h"
#include "Factory/CommandRegistration.h"

DapGetWalletInfoQueueCommand::DapGetWalletInfoQueueCommand(const QString &asServicename, QObject *queueController, QObject *parent)
    : DapGetWalletInfoCommand(asServicename, parent)
    , m_queueController(qobject_cast<DapTransactionQueueController*>(queueController))
{
}

bool DapGetWalletInfoQueueCommand::getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                                                       QString& availableDatoshi, QString& availableCoins)
{
    if(!m_queueController)
    {
        return false;
    }
    auto queueData = m_queueController->getTransactionsInfo(walletAddr);

    Dap::Coin res = dap_uint256_scan_uninteger(datoshi.toStdString().data());
    bool isHasDatoshi = false;
    for(const auto& item: queueData)
    {
        if(ticker == item.nativeTiker)
        {
            Dap::Coin value = dap_uint256_scan_uninteger(item.fee.toStdString().data());
            res = res - value;
            isHasDatoshi = true;
            if(!item.netFee.isEmpty())
            {
                Dap::Coin value = item.netFee;
                res = res - value;
            }
        }
        if(ticker == item.ticker)
        {
            Dap::Coin value = item.value;
            res = res - value;
            isHasDatoshi = true;
        }
    }
    if(!isHasDatoshi)
    {
        return false;
    }
    availableDatoshi = res.toDatoshiString();
    availableCoins = res.toCoinsString();
    return true;
}

REGISTER_COMMAND_READ(DapGetWalletInfoQueueCommand, "wallet")
