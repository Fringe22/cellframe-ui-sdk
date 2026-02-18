#pragma once

#include "DapRequestBase.h"

class DapStakeLockTakeRequest : public DapRequestBase
{
public:
    DapStakeLockTakeRequest() = default;
    explicit DapStakeLockTakeRequest(const OperationContext& context);

    const char* className() const override { return "DapStakeLockTakeRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
