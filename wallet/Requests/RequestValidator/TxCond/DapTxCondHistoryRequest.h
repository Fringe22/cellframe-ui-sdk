#pragma once

#include "DapRequestBase.h"

class DapTxCondHistoryRequest : public DapRequestBase
{
public:
    DapTxCondHistoryRequest() = default;
    explicit DapTxCondHistoryRequest(const OperationContext& context);

    const char* className() const override { return "DapTxCondHistoryRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
