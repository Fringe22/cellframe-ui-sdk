#ifndef DAPGETWALLETHISTORYCOMMAND_H
#define DAPGETWALLETHISTORYCOMMAND_H

#include "DapGetWalletHistoryCommandBase.h"
#include <DapJsonCpp/DapJsonDocument.h>

class DapGetWalletHistoryCommand : public DapGetWalletHistoryCommandBase
{
public:
    DapGetWalletHistoryCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

    void forceStopAllOperations() override;

protected:
    void mempoolTransactionMoved(const QString& walletAddr, const QString& hash, const QString& ladgerTs = "") override;
    void mempoolTransactionFound(const QString& walletAddr, const QString& txHash, const QString& network) override;
};

#endif // DAPGETWALLETHISTORYCOMMAND_H
