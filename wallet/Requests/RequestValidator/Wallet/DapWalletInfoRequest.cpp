#include "DapWalletInfoRequest.h"
#include "Helpers/CommandKeys.h"

DapWalletInfoRequest::DapWalletInfoRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapWalletInfoRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string command;
    if (paramGet(a_params, Dap::KeysParam::WALLET_ADDRESS).empty())
    {
        std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
        if (walletName.empty()) return getError("The wallet name is not specified");
        std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
        if (network.empty()) return getError("The network name is not specified");
        command = "wallet info -w " + walletName + " -net " + network;
    }
    else
    {
        std::string walletAddr = paramGet(a_params, Dap::KeysParam::WALLET_ADDRESS);
        if (walletAddr.empty()) return getError("The walletAddr is not specified");
        command = "wallet info -addr " + walletAddr;
    }

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
    {
        return getError("The node url is not specified.");
    }

    return requestToNodeJSON(command, nodeUrl);
}
