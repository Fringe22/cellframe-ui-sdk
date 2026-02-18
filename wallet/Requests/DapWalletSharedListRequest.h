#ifndef DAPWALLETSHAREDLISTREQUEST_H
#define DAPWALLETSHAREDLISTREQUEST_H

#include "DapRequestBase.h"

class DapWalletSharedListRequest : public DapRequestBase
{
public:
    DapWalletSharedListRequest() = default;
    explicit DapWalletSharedListRequest(const OperationContext& context);

    const char* className() const override { return "DapWalletSharedListRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};

#endif // DAPWALLETSHAREDLISTREQUEST_H
