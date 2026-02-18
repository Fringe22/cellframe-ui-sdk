#ifndef DAPSHAREDHOLDREQUEST_H
#define DAPSHAREDHOLDREQUEST_H

#include "DapRequestBase.h"

class DapSharedHoldRequest : public DapRequestBase
{
public:
    DapSharedHoldRequest() = default;
    explicit DapSharedHoldRequest(const OperationContext& context);

    const char* className() const override { return "DapSharedHoldRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};

#endif // DAPSHAREDHOLDREQUEST_H
