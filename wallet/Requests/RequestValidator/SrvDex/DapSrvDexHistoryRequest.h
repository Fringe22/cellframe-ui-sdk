#pragma once

#include "DapRequestBase.h"

class DapSrvDexHistoryRequest : public DapRequestBase
{
public:
    DapSrvDexHistoryRequest() = default;
    explicit DapSrvDexHistoryRequest(const OperationContext& context);

    const char* className() const override { return "DapSrvDexHistoryRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
