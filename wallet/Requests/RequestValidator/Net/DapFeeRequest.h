#pragma once

#include "DapRequestBase.h"

class DapFeeRequest : public DapRequestBase
{
public:
    DapFeeRequest() = default;
    explicit DapFeeRequest(const OperationContext& context);

    const char* className() const override { return "DapFeeRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
