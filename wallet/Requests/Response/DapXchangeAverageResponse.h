#pragma once

#include <string>
#include <utility>
#include <cstdint>

#include "RequestValidator/Xchange/DapXchangeAverageRequest.h"

class DapXchangeAverageResponse : public DapXchangeAverageRequest
{
public:
    DapXchangeAverageResponse() = default;

    std::pair<int64_t, std::string> getXchangeAverage(const Dap::ParamMap& a_params);
};
