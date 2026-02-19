#pragma once

#include "DapAbstractCommand.h"

class DapGetXchangeTokenPriceHistory : public DapAbstractCommand
{
public:
    explicit DapGetXchangeTokenPriceHistory(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
