#pragma once

#include "DapAbstractCommand.h"

class DapWalletSharedListCommand : public DapAbstractCommand
{
public:
    explicit DapWalletSharedListCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
