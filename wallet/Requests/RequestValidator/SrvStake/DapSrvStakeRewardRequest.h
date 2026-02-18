#pragma once

#include "DapRequestBase.h"

class DapSrvStakeRewardRequest : public DapRequestBase
{
public:
    DapSrvStakeRewardRequest() = default;
    explicit DapSrvStakeRewardRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvStakeRewardRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
