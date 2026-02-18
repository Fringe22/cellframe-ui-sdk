#pragma once

#include "DapRequestBase.h"

class DapNetGoRequest : public DapRequestBase
{
public:
    DapNetGoRequest() = default;
    explicit DapNetGoRequest(const OperationContext& context);

    const char* className() const override { return "DapNetGoRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
