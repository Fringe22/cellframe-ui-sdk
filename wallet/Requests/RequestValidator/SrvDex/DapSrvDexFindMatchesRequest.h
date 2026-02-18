#pragma once

#include "DapRequestBase.h"

class DapSrvDexFindMatchesRequest : public DapRequestBase
{
public:
    DapSrvDexFindMatchesRequest() = default;
    explicit DapSrvDexFindMatchesRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexFindMatchesRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
