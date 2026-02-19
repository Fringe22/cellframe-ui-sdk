#pragma once

#include "DapAbstractCommand.h"

class DapWalletSharedInfoCommand : public DapAbstractCommand
{
public:
    explicit DapWalletSharedInfoCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
