#pragma once

#include "DapRequestBase.h"

class DapSrvStakeOrderCreateStakerRequest : public DapRequestBase
{
public:
    DapSrvStakeOrderCreateStakerRequest() = default;
    explicit DapSrvStakeOrderCreateStakerRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvStakeOrderCreateStakerRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
