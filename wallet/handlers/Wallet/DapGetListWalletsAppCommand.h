#pragma once

#include "DapAbstractCommand.h"

class DapGetListWalletsAppCommand : public DapAbstractCommand
{
public:
    explicit DapGetListWalletsAppCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
