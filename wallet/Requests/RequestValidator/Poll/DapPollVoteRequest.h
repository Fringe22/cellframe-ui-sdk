#pragma once

#include "DapRequestBase.h"

class DapPollVoteRequest : public DapRequestBase
{
public:
    DapPollVoteRequest() = default;
    explicit DapPollVoteRequest(const OperationContext& context);

    const char* className() const override { return "DapPollVoteRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
