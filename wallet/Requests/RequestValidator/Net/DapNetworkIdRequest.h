#pragma once

#include "DapRequestBase.h"

class DapNetworkIdRequest : public DapRequestBase
{
public:
    DapNetworkIdRequest() = default;
    explicit DapNetworkIdRequest(const OperationContext& context);

    const char* className() const override { return "DapNetworkIdRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
