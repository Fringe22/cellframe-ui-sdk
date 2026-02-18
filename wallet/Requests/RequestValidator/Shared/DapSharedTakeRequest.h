#ifndef DAPSHAREDTAKEREQUEST_H
#define DAPSHAREDTAKEREQUEST_H

#include "DapRequestBase.h"

class DapSharedTakeRequest : public DapRequestBase
{
public:
    DapSharedTakeRequest() = default;
    explicit DapSharedTakeRequest(const OperationContext& context);

    const char* className() const override { return "DapSharedTakeRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;
};

#endif // DAPSHAREDTAKEREQUEST_H
