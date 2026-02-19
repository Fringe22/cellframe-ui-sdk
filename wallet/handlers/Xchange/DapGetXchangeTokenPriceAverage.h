#pragma once

#include "DapAbstractCommand.h"

class DapGetXchangeTokenPriceAverage : public DapAbstractCommand
{
public:
    explicit DapGetXchangeTokenPriceAverage(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
