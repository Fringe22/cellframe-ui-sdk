#pragma once

#include "DapRequestBase.h"

class DapRunToolCmdRequest : public DapRequestBase
{
public:
    DapRunToolCmdRequest() = default;
    explicit DapRunToolCmdRequest(const OperationContext& context);

    const char* className() const override { return "DapRunToolCmdRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
