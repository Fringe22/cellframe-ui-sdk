#pragma once

#include "DapAbstractCommand.h"

class DapTransactionsInfoQueueCommand : public DapAbstractCommand
{
public:
    explicit DapTransactionsInfoQueueCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
