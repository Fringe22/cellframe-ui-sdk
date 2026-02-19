#ifndef DAPMEMPOOLLISTCOMMAND_H
#define DAPMEMPOOLLISTCOMMAND_H

#include "History/DapGetWalletHistoryCommandBase.h"

class DapMempoolListCommand : public DapGetWalletHistoryCommandBase
{
public:
    explicit DapMempoolListCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPMEMPOOLLISTCOMMAND_H
