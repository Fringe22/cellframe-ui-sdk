#pragma once

#include "DapRequestBase.h"

class DapTxHistoryByTxRequest : public DapRequestBase
{
public:
    DapTxHistoryByTxRequest() = default;
    explicit DapTxHistoryByTxRequest(const OperationContext& context);
    virtual ~DapTxHistoryByTxRequest() = default;

    const char* className() const override { return "DapTxHistoryByTxRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
