#pragma once

#include "DapAbstractCommand.h"

class DapGetXchangeTokenPair : public DapAbstractCommand
{
public:
    explicit DapGetXchangeTokenPair(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
