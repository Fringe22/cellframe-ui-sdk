#pragma once

#include "DapRequestBase.h"

class DapNodeListRequest : public DapRequestBase
{
public:
    DapNodeListRequest() = default;
    explicit DapNodeListRequest(const OperationContext& context);

    const char* className() const override { return "DapNodeListRequest"; }
    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;

    // Returns raw text content of "result" field from JSON-RPC response
    std::string requestToNodeText(const Dap::ParamMap& a_params);
};
