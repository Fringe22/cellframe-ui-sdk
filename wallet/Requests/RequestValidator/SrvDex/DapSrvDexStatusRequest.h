#pragma once

#include "DapRequestBase.h"

class DapSrvDexStatusRequest : public DapRequestBase
{
public:
    DapSrvDexStatusRequest() = default;
    explicit DapSrvDexStatusRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexStatusRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
