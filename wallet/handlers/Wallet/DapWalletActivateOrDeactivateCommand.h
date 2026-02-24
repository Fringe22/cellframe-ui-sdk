#pragma once

#include "DapAbstractCommand.h"

class DapWalletActivateOrDeactivateCommand : public DapAbstractCommand
{
public:
    explicit DapWalletActivateOrDeactivateCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
