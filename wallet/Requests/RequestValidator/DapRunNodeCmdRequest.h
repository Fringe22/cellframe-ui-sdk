#pragma once

#include "DapRequestBase.h"

class DapRunNodeCmdRequest : public DapRequestBase
{
public:
    DapRunNodeCmdRequest() = default;
    explicit DapRunNodeCmdRequest(const OperationContext& context);

    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;

    const char* className() const override { return "DapRunNodeCmdRequest"; }
};
