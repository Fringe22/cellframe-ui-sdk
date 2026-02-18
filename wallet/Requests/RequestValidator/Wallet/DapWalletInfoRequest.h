#pragma once

#include "DapRequestBase.h"

class DapWalletInfoRequest : public DapRequestBase
{
public:
    DapWalletInfoRequest() = default;
    explicit DapWalletInfoRequest(const OperationContext& context);

    const char* className() const override { return "DapWalletInfoRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
