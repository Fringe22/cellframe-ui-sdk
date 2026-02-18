#pragma once

#include "DapRequestBase.h"

class DapListTokensRequest : public DapRequestBase
{
public:
    DapListTokensRequest() = default;
    explicit DapListTokensRequest(const OperationContext& context);

    const char* className() const override { return "DapListTokensRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
