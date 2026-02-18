#pragma once

#include <string>

#include "RequestValidator/Net/DapFeeRequest.h"
#include "../../handlers/CommandType.h"

class DapFeeResponse : public DapFeeRequest
{
public:
    DapFeeResponse() = default;

    NetworkSpace::FeeInfoStruct getFee(const Dap::ParamMap& a_params);
};
