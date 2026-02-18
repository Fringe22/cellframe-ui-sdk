#pragma once

#include "DapRequestBase.h"

class DapBlockListSignedInfoRequest : public DapRequestBase
{
public:
    DapBlockListSignedInfoRequest() = default;
    explicit DapBlockListSignedInfoRequest(const OperationContext& context);

    const char* className() const override { return "DapBlockListSignedInfoRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
