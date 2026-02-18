#pragma once

#include <string>

#include "RequestValidator/Wallet/DapWalletInfoRequest.h"
#include "../../handlers/CommandType.h"

class DapWalletInfoResponse : public DapWalletInfoRequest
{
public:
    DapWalletInfoResponse() = default;

    DapWalletSpace::WalletInfoType getWalletInfo(const Dap::ParamMap& a_params);
};
