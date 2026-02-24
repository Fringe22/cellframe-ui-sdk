#pragma once

#include "DapAbstractCommand.h"

class DapCreatePassForWallet : public DapAbstractCommand
{
public:
    explicit DapCreatePassForWallet(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    static constexpr const char* SUCCESSFULL_MESSAGE = "successfully converted";
};
