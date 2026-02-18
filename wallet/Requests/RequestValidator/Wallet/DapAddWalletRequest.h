#pragma once

#include "DapRequestBase.h"

class DapAddWalletRequest : public DapRequestBase
{
public:
    DapAddWalletRequest() = default;
    explicit DapAddWalletRequest(const OperationContext& context);

    const char* className() const override { return "DapAddWalletRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
