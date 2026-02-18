#pragma once

#include "DapRequestBase.h"

class DapNodeDumpRequest : public DapRequestBase
{
public:
    DapNodeDumpRequest() = default;
    explicit DapNodeDumpRequest(const OperationContext& context);

    const char* className() const override { return "DapNodeDumpRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
