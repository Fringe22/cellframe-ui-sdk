#pragma once

#include <string>

#include "RequestValidator/Wallet/DapWalletInfoRequest.h"
#include "../../handlers/CommandType.h"

class DapWalletInfoResponse : public DapWalletInfoRequest
{
public:
    DapWalletInfoResponse() = default;
    explicit DapWalletInfoResponse(const OperationContext& context)
        : DapWalletInfoRequest(context) {}

    DapWalletSpace::WalletInfoType getWalletInfo(const Dap::ParamMap& a_params);
};
