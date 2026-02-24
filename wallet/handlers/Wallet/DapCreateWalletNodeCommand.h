#pragma once

#include "DapAbstractCommand.h"

class DapCreateWalletNodeCommand : public DapAbstractCommand
{
public:
    static constexpr const char* SUCCESS = "success";
    static constexpr const char* MESSAGE = "message";
    static constexpr const char* WALLET_NAME = "walletName";
    static constexpr const char* SIGNATURE_TYPE = "signatureType";
    static constexpr const char* USE_EXISTING = "useExisting";

    explicit DapCreateWalletNodeCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};
