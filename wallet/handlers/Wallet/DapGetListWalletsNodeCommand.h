#pragma once

#include "DapAbstractCommand.h"

class DapGetListWalletsNodeCommand : public DapAbstractCommand
{
public:
    explicit DapGetListWalletsNodeCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
