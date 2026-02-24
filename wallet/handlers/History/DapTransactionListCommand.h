#ifndef DAPTRANSACTIONLISTCOMMAND_H
#define DAPTRANSACTIONLISTCOMMAND_H

#include "DapGetWalletHistoryCommandBase.h"

class DapTransactionListCommand : public DapGetWalletHistoryCommandBase
{
public:
    DapTransactionListCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPTRANSACTIONLISTCOMMAND_H
