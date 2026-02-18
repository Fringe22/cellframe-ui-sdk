#ifndef DAPSHAREDREFILLREQUEST_H
#define DAPSHAREDREFILLREQUEST_H

#include "DapRequestBase.h"

class DapSharedRefillRequest : public DapRequestBase
{
public:
    DapSharedRefillRequest() = default;
    explicit DapSharedRefillRequest(const OperationContext& context);

    const char* className() const override { return "DapSharedRefillRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};

#endif // DAPSHAREDREFILLREQUEST_H
