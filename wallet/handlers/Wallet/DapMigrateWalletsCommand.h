#pragma once

#include "DapAbstractCommand.h"

class DapMigrateWalletsCommand : public DapAbstractCommand
{
public:
    explicit DapMigrateWalletsCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
