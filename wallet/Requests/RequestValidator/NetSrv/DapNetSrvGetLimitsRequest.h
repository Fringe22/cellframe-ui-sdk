#pragma once

#include "DapRequestBase.h"

class DapNetSrvGetLimitsRequest : public DapRequestBase
{
public:
    DapNetSrvGetLimitsRequest() = default;
    explicit DapNetSrvGetLimitsRequest(const OperationContext& context);

    const char* className() const override { return "DapNetSrvGetLimitsRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
