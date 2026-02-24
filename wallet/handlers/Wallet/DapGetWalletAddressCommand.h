#pragma once

#include "DapAbstractCommand.h"

class DapGetWalletAddressCommand : public DapAbstractCommand
{
public:
    explicit DapGetWalletAddressCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
