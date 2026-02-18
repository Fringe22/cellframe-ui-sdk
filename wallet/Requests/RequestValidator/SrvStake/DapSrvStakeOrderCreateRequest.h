#pragma once

#include "DapRequestBase.h"

class DapSrvStakeOrderCreateRequest : public DapRequestBase
{
public:
    DapSrvStakeOrderCreateRequest() = default;
    explicit DapSrvStakeOrderCreateRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvStakeOrderCreateRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
