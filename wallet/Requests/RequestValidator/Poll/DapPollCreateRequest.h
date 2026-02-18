#pragma once

#include "DapRequestBase.h"

class DapPollCreateRequest : public DapRequestBase
{
public:
    DapPollCreateRequest() = default;
    explicit DapPollCreateRequest(const OperationContext& context);

    const char* className() const override { return "DapPollCreateRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
