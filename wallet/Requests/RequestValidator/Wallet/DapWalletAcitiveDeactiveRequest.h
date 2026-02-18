#pragma once

#include "DapRequestBase.h"

class DapWalletAcitiveDeactiveRequest : public DapRequestBase
{
public:
    DapWalletAcitiveDeactiveRequest() = default;
    explicit DapWalletAcitiveDeactiveRequest(const OperationContext& context);

    const char* className() const override { return "DapWalletAcitiveDeactiveRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};
