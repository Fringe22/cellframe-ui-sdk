#ifndef DAPLEDGERTXHASHCOMMAND_H
#define DAPLEDGERTXHASHCOMMAND_H

#include "DapAbstractCommand.h"

class DapLedgerTxHashCommand : public DapAbstractCommand
{
public:
    explicit DapLedgerTxHashCommand(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DAPLEDGERTXHASHCOMMAND_H
