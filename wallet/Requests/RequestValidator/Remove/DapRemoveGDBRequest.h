#pragma once

#include "DapRequestBase.h"

class DapRemoveGDBRequest : public DapRequestBase
{
public:
    DapRemoveGDBRequest() = default;
    explicit DapRemoveGDBRequest(const OperationContext& context);

    const char* className() const override { return "DapRemoveGDBRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
