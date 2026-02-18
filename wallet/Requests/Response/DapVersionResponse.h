#pragma once

#include <string>

#include "RequestValidator/DapVersionRequest.h"

class DapVersionResponse : public DapVersionRequest
{
public:
    DapVersionResponse() = default;

    std::string getVersion(const Dap::ParamMap& a_params);
};
