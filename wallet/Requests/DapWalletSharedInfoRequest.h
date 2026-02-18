#ifndef DAPWALLETSHAREDINFOREREQUEST_H
#define DAPWALLETSHAREDINFOREREQUEST_H

#include "DapRequestBase.h"

class DapWalletSharedInfoRequest : public DapRequestBase
{
public:
    DapWalletSharedInfoRequest() = default;
    explicit DapWalletSharedInfoRequest(const OperationContext& context);

    const char* className() const override { return "DapWalletSharedInfoRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};

#endif // DAPWALLETSHAREDINFOREREQUEST_H
