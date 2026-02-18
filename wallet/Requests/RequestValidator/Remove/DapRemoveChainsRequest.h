#pragma once

#include "DapRequestBase.h"

class DapRemoveChainsRequest : public DapRequestBase
{
public:
    DapRemoveChainsRequest() = default;
    explicit DapRemoveChainsRequest(const OperationContext& context);

    const char* className() const override { return "DapRemoveChainsRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
