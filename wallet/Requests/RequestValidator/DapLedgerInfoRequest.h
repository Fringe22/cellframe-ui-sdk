#pragma once

#include "DapRequestBase.h"

class DapLedgerInfoRequest : public DapRequestBase
{
public:
    DapLedgerInfoRequest() = default;
    explicit DapLedgerInfoRequest(const OperationContext& context);

    const char* className() const override { return "DapLedgerInfoRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
