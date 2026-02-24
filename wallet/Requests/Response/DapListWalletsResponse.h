#pragma once

#include <string>
#include <map>
#include <vector>

#include "RequestValidator/Wallet/DapListWalletsRequest.h"
#include "Helpers/CommandKeys.h"

struct WalletListEntry
{
    std::string name;
    std::string status;
    std::string signs;
    bool signDeprecated = false;
};

class DapListWalletsResponse : public DapListWalletsRequest
{
public:
    DapListWalletsResponse() = default;
    explicit DapListWalletsResponse(const OperationContext& context)
        : DapListWalletsRequest(context) {}

    /// Deprecated
    std::map<std::string, std::string> getListWallets_depricated(const Dap::ParamMap& a_params);

    std::vector<WalletListEntry> getListWallets(const Dap::ParamMap& a_params);
};
