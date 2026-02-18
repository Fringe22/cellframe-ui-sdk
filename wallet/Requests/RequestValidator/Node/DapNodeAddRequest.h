#pragma once

#include "DapRequestBase.h"

class DapNodeAddRequest : public DapRequestBase
{
public:
    DapNodeAddRequest() = default;
    explicit DapNodeAddRequest(const OperationContext& context);

    const char* className() const override { return "DapNodeAddRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
