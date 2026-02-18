#pragma once

#include <string>

#include "RequestValidator/DapVersionRequest.h"

class DapVersionResponse : public DapVersionRequest
{
public:
    DapVersionResponse() = default;
    explicit DapVersionResponse(const OperationContext& context)
        : DapVersionRequest(context) {}

    std::string getVersion(const Dap::ParamMap& a_params);
};
