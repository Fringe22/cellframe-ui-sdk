#pragma once

#include "DapRequestBase.h"

class DapPollDumpRequest : public DapRequestBase
{
public:
    DapPollDumpRequest() = default;
    explicit DapPollDumpRequest(const OperationContext& context);

    const char* className() const override { return "DapPollDumpRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
