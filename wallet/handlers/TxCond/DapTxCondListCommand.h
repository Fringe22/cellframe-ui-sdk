#pragma once

#include "DapAbstractCommand.h"

class DapTxCondListCommand : public DapAbstractCommand
{
public:
    explicit DapTxCondListCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
