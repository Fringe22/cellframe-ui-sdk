#include "DapAddWalletRequest.h"
#include "Helpers/CommandKeys.h"

DapAddWalletRequest::DapAddWalletRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapAddWalletRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    if (walletName.empty()) return getError("The wallet name is not specified.");

    std::string sign = paramGet(a_params, Dap::KeysParam::SIGN);

    std::string command;

    if (sign.empty()) return getError("The sign is not specified.");

    command = "wallet new -w " + walletName + " -sign " + sign;

    std::string hash = paramGet(a_params, Dap::KeysParam::HASH);
    if (!hash.empty())
        command += " -restore " + hash;

    std::string password = paramGet(a_params, Dap::KeysParam::WALLET_PASSWORD);
    if (!password.empty())
        command += " -password " + password;

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    return requestToNodeJSON(command, nodeUrl);
}
