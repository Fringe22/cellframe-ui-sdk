#pragma once

#include <string>

#include "RequestValidator/Net/DapNetworkStatusRequest.h"
#include "../../handlers/CommandType.h"

class DapNetworkStatusResponse : public DapNetworkStatusRequest
{
public:
    DapNetworkStatusResponse() = default;

    NetworkSpace::NetworkStatus getNetworkStatus(const Dap::ParamMap& a_params, std::string* errorMessage = nullptr);
};
