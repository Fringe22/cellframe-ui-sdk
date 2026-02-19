#pragma once

#include "DapAbstractCommand.h"

class DapGetXchangeOrdersList : public DapAbstractCommand
{
public:
    explicit DapGetXchangeOrdersList(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
