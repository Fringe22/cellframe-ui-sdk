#pragma once

#include "DapRequestBase.h"

class DapHelpDictionaryRequest : public DapRequestBase
{
public:
    explicit DapHelpDictionaryRequest(const OperationContext& context);

    Dap::DapJsonResult requestToNode(const Dap::ParamMap& a_params) override;

    const char* className() const override { return "DapHelpDictionaryRequest"; }
};
