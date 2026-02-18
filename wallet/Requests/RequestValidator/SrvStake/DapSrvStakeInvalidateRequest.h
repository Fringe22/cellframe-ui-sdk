#pragma once

#include "DapRequestBase.h"

class DapSrvStakeInvalidateRequest : public DapRequestBase
{
public:
    DapSrvStakeInvalidateRequest() = default;
    explicit DapSrvStakeInvalidateRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvStakeInvalidateRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
