#pragma once

#include "DapRequestBase.h"

class DapSrvStakeCheckRequest : public DapRequestBase
{
public:
    DapSrvStakeCheckRequest() = default;
    explicit DapSrvStakeCheckRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvStakeCheckRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
