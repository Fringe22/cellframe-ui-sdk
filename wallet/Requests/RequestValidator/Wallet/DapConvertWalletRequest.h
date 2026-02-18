#pragma once

#include "DapRequestBase.h"

class DapConvertWalletRequest : public DapRequestBase
{
public:
    DapConvertWalletRequest() = default;
    explicit DapConvertWalletRequest(const OperationContext& context);

    const char* className() const override { return "DapConvertWalletRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
