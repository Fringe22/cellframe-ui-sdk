#pragma once

#include "DapRequestBase.h"

class DapSrvStakeListKeysRequest : public DapRequestBase
{
public:
    DapSrvStakeListKeysRequest() = default;
    explicit DapSrvStakeListKeysRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvStakeListKeysRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
