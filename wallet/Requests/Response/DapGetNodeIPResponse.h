#pragma once

#include <string>
#include <map>
#include <utility>

#include "RequestValidator/Node/DapNodeListRequest.h"

class DapGetNodeIPResponse : public DapNodeListRequest
{
public:
    DapGetNodeIPResponse() = default;
    explicit DapGetNodeIPResponse(const OperationContext& context)
        : DapNodeListRequest(context) {}

    std::map<std::string, std::pair<std::string, int>> getNodeIPs(const Dap::ParamMap& a_params);
};
