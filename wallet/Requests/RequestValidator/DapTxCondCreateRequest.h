#pragma once

#include "DapRequestBase.h"

class DapTxCondCreateRequest : public DapRequestBase
{
public:
    DapTxCondCreateRequest() = default;
    explicit DapTxCondCreateRequest(const OperationContext& context);

    const char* className() const override { return "DapTxCondCreateRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
