#pragma once

#include "DapRequestBase.h"

class DapTxCondListRequest : public DapRequestBase
{
public:
    DapTxCondListRequest() = default;
    explicit DapTxCondListRequest(const OperationContext& context);

    const char* className() const override { return "DapTxCondListRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
