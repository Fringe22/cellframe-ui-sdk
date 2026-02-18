#pragma once

#include <string>
#include <map>

#include "RequestValidator/DapListTokensRequest.h"
#include "../../handlers/CommandType.h"

class DapListTokensResponse : public DapListTokensRequest
{
public:
    DapListTokensResponse() = default;

    std::map<std::string, LedgerSpace::TokensData> getListTokens(const Dap::ParamMap& a_params);
};
