#pragma once

#include "DapAbstractCommand.h"

class DapCheckQueueTransactionCommand : public DapAbstractCommand
{
public:
    explicit DapCheckQueueTransactionCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
