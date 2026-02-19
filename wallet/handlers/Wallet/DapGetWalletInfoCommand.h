#pragma once

#include "DapAbstractCommand.h"

/**
 * @brief Base command for getting wallet info
 *
 * @note This class uses Template Method pattern with virtual methods:
 * - getAvailableBalance() - overridden in DapGetWalletInfoQueueCommand for queue support
 * - getWalletPath()/isNodeWallet() - overridden for wallet integration
 */
class DapGetWalletInfoCommand : public DapAbstractCommand
{
public:
    explicit DapGetWalletInfoCommand(const std::string& name);

    void forceStopAllOperations() override;

    DapJsonValue executeCommand(const DapJsonObject& params) override;

protected:
    virtual bool getAvailableBalance(const std::string& walletAddr, const std::string& datoshi, const std::string& ticker,
                                    std::string& availableDatoshi, std::string& availableCoins);

    virtual std::string getWalletPath(const std::string& walletName);

    virtual bool isNodeWallet(const std::string& walletName);
};
