#pragma once

#include "DapBaseManagerCommand.h"

class DapGetListNetworkManager : public DapBaseManagerCommand
{
public:
    explicit DapGetListNetworkManager(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
