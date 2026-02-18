#pragma once

#include "DapRequestBase.h"

class DapListNetworksRequest : public DapRequestBase
{
public:
    DapListNetworksRequest();
    explicit DapListNetworksRequest(const OperationContext& context);

    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;

    const char* className() const override { return "DapListNetworksRequest"; }
};
