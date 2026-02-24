#pragma once

#include "DapAbstractCommand.h"

class DapMoveWalletCommand : public DapAbstractCommand
{
public:
    explicit DapMoveWalletCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
