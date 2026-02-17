#ifndef DAPGETWALLETINFOQUEUECOMMAND_H
#define DAPGETWALLETINFOQUEUECOMMAND_H

#include <QPointer>

#include "DapGetWalletInfoCommand.h"
#include "DapTransactionQueueController.h"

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
    DapGetWalletInfoQueueCommand(const QString &asServicename, QObject *queueController = nullptr, QObject *parent = nullptr);

protected:
    /// Calculate available balance considering pending transactions in queue
    bool getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                             QString& availableDatoshi, QString& availableCoins) override;
    
    /// Get wallet path from CommandRouter/WalletManager
    QString getWalletPath(const QString& walletName) override;
    
    /// Check if wallet is a node wallet via CommandRouter
    bool isNodeWallet(const QString& walletName) override;

private:
    QPointer<DapTransactionQueueController> m_queueController = nullptr;
};

#endif // DAPGETWALLETINFOQUEUECOMMAND_H
