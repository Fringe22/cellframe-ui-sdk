#include "DapConvertWalletRequest.h"
#include "Helpers/CommandKeys.h"

DapConvertWalletRequest::DapConvertWalletRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapConvertWalletRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    if (walletName.empty())
    {
        return getError("The wallet name is not specified.");
    }
    std::string pass = paramGet(a_params, Dap::KeysParam::WALLET_PASSWORD);
    if (pass.empty())
    {
        return getError("The password is not specified.");
    }

    std::string command = "wallet convert -w " + walletName + " -password " + pass;

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
    {
        return getError("The node url is not specified.");
    }

    return requestToNodeJSON(command, nodeUrl);
}
