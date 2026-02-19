#pragma once

#include "DapAbstractCommand.h"

class DapCreateOrderValidatorCommand : public DapAbstractCommand
{
public:
    explicit DapCreateOrderValidatorCommand(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
