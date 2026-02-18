#pragma once

#include "DapRequestBase.h"

class DapNetworkStatusRequest : public DapRequestBase
{
public:
    DapNetworkStatusRequest() = default;
    explicit DapNetworkStatusRequest(const OperationContext& context);

    const char* className() const override { return "DapNetworkStatusRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
