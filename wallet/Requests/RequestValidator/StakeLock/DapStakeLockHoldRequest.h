#pragma once

#include "DapRequestBase.h"

class DapStakeLockHoldRequest : public DapRequestBase
{
public:
    DapStakeLockHoldRequest() = default;
    explicit DapStakeLockHoldRequest(const OperationContext& context);

    const char* className() const override { return "DapStakeLockHoldRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
