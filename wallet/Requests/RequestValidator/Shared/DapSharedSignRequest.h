#ifndef DAPSHAREDSIGNREQUEST_H
#define DAPSHAREDSIGNREQUEST_H

#include "DapRequestBase.h"

class DapSharedSignRequest : public DapRequestBase
{
public:
    DapSharedSignRequest() = default;
    explicit DapSharedSignRequest(const OperationContext& context);

    const char* className() const override { return "DapSharedSignRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};

#endif // DAPSHAREDSIGNREQUEST_H
