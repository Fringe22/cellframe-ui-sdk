#pragma once

#include "DapAbstractCommand.h"

class DapTxCondHistoryCommand : public DapAbstractCommand
{
public:
    explicit DapTxCondHistoryCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
