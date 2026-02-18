#pragma once

#include "DapRequestBase.h"

class DapXchangeTokenPairListRequest : public DapRequestBase
{
public:
    DapXchangeTokenPairListRequest() = default;
    explicit DapXchangeTokenPairListRequest(const OperationContext& context);

    const char* className() const override { return "DapXchangeTokenPairListRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
