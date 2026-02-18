#pragma once

#include "DapRequestBase.h"

class DapMempoolListRequest : public DapRequestBase
{
public:
    DapMempoolListRequest() = default;
    explicit DapMempoolListRequest(const OperationContext& context);

    const char* className() const override { return "DapMempoolListRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
