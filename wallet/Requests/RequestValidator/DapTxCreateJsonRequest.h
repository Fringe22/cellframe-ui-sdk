#pragma once

#include "DapRequestBase.h"

class DapTxCreateJsonRequest : public DapRequestBase
{
public:
    DapTxCreateJsonRequest() = default;
    explicit DapTxCreateJsonRequest(const OperationContext& context);

    const char* className() const override { return "DapTxCreateJsonRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
