#pragma once

#include "DapRequestBase.h"

class DapTxHistoryRequest : public DapRequestBase
{
public:
    DapTxHistoryRequest() = default;
    explicit DapTxHistoryRequest(const OperationContext& context);

    const char* className() const override { return "DapTxHistoryRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
