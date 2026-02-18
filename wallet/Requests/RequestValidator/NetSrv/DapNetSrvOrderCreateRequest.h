#pragma once

#include "DapRequestBase.h"

class DapNetSrvOrderCreateRequest : public DapRequestBase
{
public:
    DapNetSrvOrderCreateRequest() = default;
    explicit DapNetSrvOrderCreateRequest(const OperationContext& context);

    const char* className() const override { return "DapNetSrvOrderCreateRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
