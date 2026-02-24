#pragma once

#include "DapAbstractCommand.h"

class DapBlockListSignedCommand : public DapAbstractCommand
{
public:
    explicit DapBlockListSignedCommand(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
