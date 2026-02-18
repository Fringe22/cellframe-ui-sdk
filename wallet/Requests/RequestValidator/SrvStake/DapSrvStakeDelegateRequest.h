#pragma once

#include "DapRequestBase.h"

class DapSrvStakeDelegateRequest : public DapRequestBase
{
public:
    DapSrvStakeDelegateRequest() = default;
    explicit DapSrvStakeDelegateRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvStakeDelegateRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
