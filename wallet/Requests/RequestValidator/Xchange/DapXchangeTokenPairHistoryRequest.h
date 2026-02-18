#pragma once

#include "DapRequestBase.h"

class DapXchangeTokenPairHistoryRequest : public DapRequestBase
{
public:
    DapXchangeTokenPairHistoryRequest() = default;
    explicit DapXchangeTokenPairHistoryRequest(const OperationContext& context);

    const char* className() const override { return "DapXchangeTokenPairHistoryRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
