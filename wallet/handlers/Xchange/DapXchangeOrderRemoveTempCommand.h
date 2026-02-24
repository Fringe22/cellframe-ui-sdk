#pragma once

#include "DapAbstractCommand.h"

class DapXchangeOrderRemoveTempCommand : public DapAbstractCommand
{
public:
    explicit DapXchangeOrderRemoveTempCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
