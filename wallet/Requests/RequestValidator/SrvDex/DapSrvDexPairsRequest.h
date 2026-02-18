#pragma once

#include "DapRequestBase.h"

class DapSrvDexPairsRequest : public DapRequestBase
{
public:
    DapSrvDexPairsRequest() = default;
    explicit DapSrvDexPairsRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexPairsRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
