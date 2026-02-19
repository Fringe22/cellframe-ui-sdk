#pragma once

#include "DapAbstractCommand.h"

class DapGetListKeysCommand : public DapAbstractCommand
{
public:
    explicit DapGetListKeysCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
