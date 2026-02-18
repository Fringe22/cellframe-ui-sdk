#pragma once

#include "DapRequestBase.h"

class DapListWalletsRequest : public DapRequestBase
{
public:
    DapListWalletsRequest();
    explicit DapListWalletsRequest(const OperationContext& context);

    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;

    const char* className() const override { return "DapListWalletsRequest"; }
};
