#pragma once

#include "DapRequestBase.h"

class DapMempoolCheckRequest : public DapRequestBase
{
public:
    DapMempoolCheckRequest() = default;
    explicit DapMempoolCheckRequest(const OperationContext& context);

    const char* className() const override { return "DapMempoolCheckRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
