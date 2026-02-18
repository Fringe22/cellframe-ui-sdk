#pragma once

#include "DapRequestBase.h"

class DapVersionRequest : public DapRequestBase
{
public:
    DapVersionRequest();
    explicit DapVersionRequest(const OperationContext& context);

    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;

    const char* className() const override { return "DapVersionRequest"; }
};
