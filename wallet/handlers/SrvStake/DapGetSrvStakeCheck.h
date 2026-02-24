#pragma once

#include "DapAbstractCommand.h"

class DapGetSrvStakeCheck : public DapAbstractCommand
{
public:
    explicit DapGetSrvStakeCheck(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
