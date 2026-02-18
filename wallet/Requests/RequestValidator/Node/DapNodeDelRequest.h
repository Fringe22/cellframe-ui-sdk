#pragma once

#include "DapRequestBase.h"

class DapNodeDelRequest : public DapRequestBase
{
public:
    DapNodeDelRequest() = default;
    explicit DapNodeDelRequest(const OperationContext& context);

    const char* className() const override { return "DapNodeDelRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
