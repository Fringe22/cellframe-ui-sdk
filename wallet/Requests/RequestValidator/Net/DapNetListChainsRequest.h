#pragma once

#include "DapRequestBase.h"

class DapNetListChainsRequest : public DapRequestBase
{
public:
    DapNetListChainsRequest();
    explicit DapNetListChainsRequest(const OperationContext& context);

    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;

    const char* className() const override { return "DapNetListChainsRequest"; }
};
