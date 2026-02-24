#pragma once

#include "DapRequestBase.h"

class DapSrvDexOrderBookRequest : public DapRequestBase
{
public:
    DapSrvDexOrderBookRequest() = default;
    explicit DapSrvDexOrderBookRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexOrderBookRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
