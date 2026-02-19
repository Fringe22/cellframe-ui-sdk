#pragma once

#include "DapAbstractCommand.h"

class DapRemoveTransactionsQueueCommand : public DapAbstractCommand
{
public:
    explicit DapRemoveTransactionsQueueCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
