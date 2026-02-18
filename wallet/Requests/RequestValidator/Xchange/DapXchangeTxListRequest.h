#pragma once

#include "DapRequestBase.h"

class DapXchangeTxListRequest : public DapRequestBase
{
public:
    DapXchangeTxListRequest() = default;
    explicit DapXchangeTxListRequest(const OperationContext& context);

    const char* className() const override { return "DapXchangeTxListRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
