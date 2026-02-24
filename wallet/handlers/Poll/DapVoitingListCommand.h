#pragma once

#include "DapAbstractCommand.h"

class DapVoitingListCommand : public DapAbstractCommand
{
public:
    explicit DapVoitingListCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
