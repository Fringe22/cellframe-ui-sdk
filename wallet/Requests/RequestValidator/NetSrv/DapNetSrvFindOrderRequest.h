#pragma once

#include "DapRequestBase.h"

class DapNetSrvFindOrderRequest : public DapRequestBase
{
public:
    DapNetSrvFindOrderRequest() = default;
    explicit DapNetSrvFindOrderRequest(const OperationContext& context);

    const char* className() const override { return "DapNetSrvFindOrderRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
