#pragma once

#include "DapAbstractCommand.h"

class DapSrvStakeRemove : public DapAbstractCommand
{
public:
    explicit DapSrvStakeRemove(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
