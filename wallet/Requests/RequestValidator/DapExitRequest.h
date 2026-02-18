#pragma once

#include "DapRequestBase.h"

class DapExitRequest : public DapRequestBase
{
public:
    DapExitRequest();
    explicit DapExitRequest(const OperationContext& context);

    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;

    const char* className() const override { return "DapExitRequest"; }
};
