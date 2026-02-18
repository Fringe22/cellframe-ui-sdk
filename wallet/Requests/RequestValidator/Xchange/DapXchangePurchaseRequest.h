#pragma once

#include "DapRequestBase.h"

class DapXchangePurchaseRequest : public DapRequestBase
{
public:
    DapXchangePurchaseRequest() = default;
    explicit DapXchangePurchaseRequest(const OperationContext& context);

    const char* className() const override { return "DapXchangePurchaseRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
