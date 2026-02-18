#pragma once

#include <string>
#include <vector>

#include "RequestValidator/Net/DapListNetworksRequest.h"

class DapListNetworksResponse : public DapListNetworksRequest
{
public:
    DapListNetworksResponse() = default;
    explicit DapListNetworksResponse(const OperationContext& context)
        : DapListNetworksRequest(context) {}

    std::vector<std::string> getListNetworks(const Dap::ParamMap& a_params);
};
