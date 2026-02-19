#pragma once

#include "DapAbstractCommand.h"

class DapCreateStakeOrder : public DapAbstractCommand
{
public:
    explicit DapCreateStakeOrder(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
