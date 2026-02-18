#pragma once

#include "DapRequestBase.h"

class DapXchangeOrderCreateRequest : public DapRequestBase
{
public:
    DapXchangeOrderCreateRequest() = default;
    explicit DapXchangeOrderCreateRequest(const OperationContext& context);

    const char* className() const override { return "DapXchangeOrderCreateRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
