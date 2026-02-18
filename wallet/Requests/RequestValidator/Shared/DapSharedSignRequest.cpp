#include "DapSharedSignRequest.h"
#include "Helpers/CommandKeys.h"

DapSharedSignRequest::DapSharedSignRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSharedSignRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        nodeUrl = "local"; // Default to LOCAL_MODE if not specified

    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string certName = paramGet(a_params, Dap::KeysParam::CERT_NAME);
    std::string txHash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    std::string hashFormat = paramGet(a_params, Dap::KeysParam::HASH_FORMAT);

    if (network.empty())
        return getError("DapSharedSignRequest requires parameter -net");
    if (txHash.empty())
        return getError("DapSharedSignRequest requires parameter -tx");
    if (walletName.empty() && certName.empty())
        return getError("DapSharedSignRequest requires parameter -w or -cert");

    std::string command = "wallet shared sign -net " + network + " -tx " + txHash;

    if (!walletName.empty())
        command += " -w " + walletName;
    if (!certName.empty())
        command += " -cert " + certName;
    if (!hashFormat.empty())
        command += " -H " + hashFormat;

    return requestToNodeJSON(command, nodeUrl);
}
