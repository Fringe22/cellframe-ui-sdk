#pragma once

#include "DapRequestBase.h"

class DapXchangeOrdersRequest : public DapRequestBase
{
public:
    DapXchangeOrdersRequest() = default;
    explicit DapXchangeOrdersRequest(const OperationContext& context);

    const char* className() const override { return "DapXchangeOrdersRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
