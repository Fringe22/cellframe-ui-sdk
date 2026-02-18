#pragma once

#include "DapRequestBase.h"

class DapSrvDexOrdersRequest : public DapRequestBase
{
public:
    DapSrvDexOrdersRequest() = default;
    explicit DapSrvDexOrdersRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexOrdersRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
