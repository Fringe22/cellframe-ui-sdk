#pragma once

#include "DapRequestBase.h"

class DapSrvDexSlippageRequest : public DapRequestBase
{
public:
    DapSrvDexSlippageRequest() = default;
    explicit DapSrvDexSlippageRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexSlippageRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
