#pragma once

#include "DapAbstractCommand.h"

class DapGetXchangeTxList : public DapAbstractCommand
{
public:
    explicit DapGetXchangeTxList(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
