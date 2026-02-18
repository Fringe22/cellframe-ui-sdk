#pragma once

#include "DapRequestBase.h"

class DapSrvDexMarketRateRequest : public DapRequestBase
{
public:
    DapSrvDexMarketRateRequest() = default;
    explicit DapSrvDexMarketRateRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexMarketRateRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
