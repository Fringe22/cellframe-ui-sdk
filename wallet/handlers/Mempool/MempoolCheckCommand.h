#pragma once

#include "DapAbstractCommand.h"

class MempoolCheckCommand : public DapAbstractCommand
{
public:
    explicit MempoolCheckCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
