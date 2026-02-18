#pragma once

#include "DapRequestBase.h"

class DapSrvStakeOrderCreateValidatorRequest : public DapRequestBase
{
public:
    DapSrvStakeOrderCreateValidatorRequest() = default;
    explicit DapSrvStakeOrderCreateValidatorRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvStakeOrderCreateValidatorRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
