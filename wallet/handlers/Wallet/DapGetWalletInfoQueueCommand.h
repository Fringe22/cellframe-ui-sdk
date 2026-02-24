#ifndef DAPGETWALLETINFOQUEUECOMMAND_H
#define DAPGETWALLETINFOQUEUECOMMAND_H

#include "DapGetWalletInfoCommand.h"

class DapTransactionQueueController;

/**
 * @brief Extended wallet info command with transaction queue and CommandRouter support
 * 
 * - Calculates available balance considering pending transactions in queue
 * - Provides wallet path and node wallet detection via CommandRouter
 * 
 * Used by UI (WalletsManagerApp, WalletsManagerNode) to show "spendable" balance.
 */
class DapGetWalletInfoQueueCommand : public DapGetWalletInfoCommand
{
public:
    explicit DapGetWalletInfoQueueCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

protected:
    bool getAvailableBalance(const std::string& walletAddr, const std::string& datoshi, const std::string& ticker,
                             std::string& availableDatoshi, std::string& availableCoins) override;

    std::string getWalletPath(const std::string& walletName) override;

    bool isNodeWallet(const std::string& walletName) override;
};

#endif // DAPGETWALLETINFOQUEUECOMMAND_H
