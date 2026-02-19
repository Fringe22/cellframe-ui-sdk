#pragma once

#include "DapBaseManagerCommand.h"

class DapGetListWalletManager : public DapBaseManagerCommand
{
public:
    explicit DapGetListWalletManager(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
