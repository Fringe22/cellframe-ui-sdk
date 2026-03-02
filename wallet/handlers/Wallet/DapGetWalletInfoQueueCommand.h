#ifndef DAPGETWALLETINFOQUEUECOMMAND_H
#define DAPGETWALLETINFOQUEUECOMMAND_H

#include <QPointer>

#include "DapGetWalletInfoCommand.h"
#include "DapTransactionQueueController.h"

/// Extended wallet info command with transaction queue support
/// Calculates available balance considering pending transactions
class DapGetWalletInfoQueueCommand : public DapGetWalletInfoCommand
{
public:
    DapGetWalletInfoQueueCommand(const QString &asServicename, QObject *queueController = nullptr, QObject *parent = nullptr);

protected:
    /// Calculate available balance considering pending transactions in queue
    bool getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                             QString& availableDatoshi, QString& availableCoins) override;

private:
    QPointer<DapTransactionQueueController> m_queueController = nullptr;
};

#endif // DAPGETWALLETINFOQUEUECOMMAND_H
