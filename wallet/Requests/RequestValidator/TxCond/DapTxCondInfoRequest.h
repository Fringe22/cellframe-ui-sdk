#pragma once

#include "DapRequestBase.h"

class DapTxCondInfoRequest : public DapRequestBase
{
public:
    DapTxCondInfoRequest() = default;
    explicit DapTxCondInfoRequest(const OperationContext& context);

    const char* className() const override { return "DapTxCondInfoRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
