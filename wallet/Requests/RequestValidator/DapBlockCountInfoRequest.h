#pragma once

#include "DapRequestBase.h"

class DapBlockCountInfoRequest : public DapRequestBase
{
public:
    DapBlockCountInfoRequest() = default;
    explicit DapBlockCountInfoRequest(const OperationContext& context);

    const char* className() const override { return "DapBlockCountInfoRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
