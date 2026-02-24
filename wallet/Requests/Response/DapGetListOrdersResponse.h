#pragma once

#include <string>
#include <vector>
#include <map>

#include "RequestValidator/NetSrv/DapNetSrvFindOrderRequest.h"

struct OrdersListResult
{
    std::vector<std::map<std::string, std::string>> orders;
    std::string error;
    bool isNodeError = false;
};

class DapGetListOrdersResponse : public DapNetSrvFindOrderRequest
{
public:
    DapGetListOrdersResponse() = default;
    explicit DapGetListOrdersResponse(const OperationContext& context)
        : DapNetSrvFindOrderRequest(context) {}

    OrdersListResult getOrdersList(const Dap::ParamMap& a_params);
};
