#pragma once

#include "DapRequestBase.h"

class DapSrvDexTvlRequest : public DapRequestBase
{
public:
    DapSrvDexTvlRequest() = default;
    explicit DapSrvDexTvlRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexTvlRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
