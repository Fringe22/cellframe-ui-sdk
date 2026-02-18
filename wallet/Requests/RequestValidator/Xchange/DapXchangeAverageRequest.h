#pragma once

#include "DapRequestBase.h"

class DapXchangeAverageRequest : public DapRequestBase
{
public:
    DapXchangeAverageRequest() = default;
    explicit DapXchangeAverageRequest(const OperationContext& context);

    const char* className() const override { return "DapXchangeAverageRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
