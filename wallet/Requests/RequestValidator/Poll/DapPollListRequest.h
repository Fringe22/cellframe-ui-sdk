#pragma once

#include "DapRequestBase.h"

class DapPollListRequest : public DapRequestBase
{
public:
    DapPollListRequest() = default;
    explicit DapPollListRequest(const OperationContext& context);

    const char* className() const override { return "DapPollListRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
