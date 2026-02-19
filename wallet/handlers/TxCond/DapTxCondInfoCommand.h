#pragma once

#include "DapAbstractCommand.h"

class DapTxCondInfoCommand : public DapAbstractCommand
{
public:
    explicit DapTxCondInfoCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
