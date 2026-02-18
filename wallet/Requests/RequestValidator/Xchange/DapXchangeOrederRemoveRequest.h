#pragma once

#include "DapRequestBase.h"

class DapXchangeOrederRemoveRequest : public DapRequestBase
{
public:
    DapXchangeOrederRemoveRequest() = default;
    explicit DapXchangeOrederRemoveRequest(const OperationContext& context);

    const char* className() const override { return "DapXchangeOrederRemoveRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
