#pragma once

#include "DapRequestBase.h"

class DapSrvDexSpreadRequest : public DapRequestBase
{
public:
    DapSrvDexSpreadRequest() = default;
    explicit DapSrvDexSpreadRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexSpreadRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
