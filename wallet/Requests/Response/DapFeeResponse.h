#pragma once

#include <string>

#include "RequestValidator/Net/DapFeeRequest.h"
#include "../../handlers/CommandType.h"

class DapFeeResponse : public DapFeeRequest
{
public:
    DapFeeResponse() = default;
    explicit DapFeeResponse(const OperationContext& context)
        : DapFeeRequest(context) {}

    NetworkSpace::FeeInfoStruct getFee(const Dap::ParamMap& a_params);
};
