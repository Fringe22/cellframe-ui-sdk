#include "DapWalletSharedInfoRequest.h"
#include "Helpers/CommandKeys.h"

DapWalletSharedInfoRequest::DapWalletSharedInfoRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapWalletSharedInfoRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string txHash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    std::string hashFormat = paramGet(a_params, Dap::KeysParam::HASH_FORMAT);

    if (network.empty())
        return getError("DapWalletSharedInfoRequest requires parameter -net");
    if (txHash.empty())
        return getError("DapWalletSharedInfoRequest requires parameter -tx");

    std::string command = "wallet shared info -net " + network + " -tx " + txHash;

    if (!hashFormat.empty())
        command += " -H " + hashFormat;

    return requestToNodeJSON(command, nodeUrl);
}
