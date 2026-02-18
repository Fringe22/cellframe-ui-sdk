#pragma once

#include "DapRequestBase.h"

class DapTxCreateRequest : public DapRequestBase
{
public:
    DapTxCreateRequest() = default;
    explicit DapTxCreateRequest(const OperationContext& context);

    const char* className() const override { return "DapTxCreateRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
