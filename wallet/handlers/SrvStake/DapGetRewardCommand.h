#pragma once

#include "DapAbstractCommand.h"

class DapGetRewardCommand : public DapAbstractCommand
{
public:
    explicit DapGetRewardCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
