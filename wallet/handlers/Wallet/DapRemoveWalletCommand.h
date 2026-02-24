#pragma once

#include "DapAbstractCommand.h"

class DapRemoveWalletCommand : public DapAbstractCommand
{
public:
    static constexpr const char* SUCCESS = "success";
    static constexpr const char* MESSAGE = "message";

    explicit DapRemoveWalletCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
