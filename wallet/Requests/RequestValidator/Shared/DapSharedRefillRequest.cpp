#include "DapSharedRefillRequest.h"
#include "Helpers/CommandKeys.h"

DapSharedRefillRequest::DapSharedRefillRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSharedRefillRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        nodeUrl = "local"; // Default to LOCAL_MODE if not specified

    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string value = paramGet(a_params, Dap::KeysParam::AMOUNT);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string txHash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    std::string hashFormat = paramGet(a_params, Dap::KeysParam::HASH_FORMAT);

    if (network.empty())
        return getError("DapSharedRefillRequest requires parameter -net");
    if (walletName.empty())
        return getError("DapSharedRefillRequest requires parameter -w");
    if (value.empty())
        return getError("DapSharedRefillRequest requires parameter -value");
    if (fee.empty())
        return getError("DapSharedRefillRequest requires parameter -fee");
    if (txHash.empty())
        return getError("DapSharedRefillRequest requires parameter -tx");

    std::string command = "wallet shared refill -net " + network + " -w " + walletName + " -value " + value
                          + " -fee " + fee + " -tx " + txHash;

    if (!hashFormat.empty())
        command += " -H " + hashFormat;

    return requestToNodeJSON(command, nodeUrl);
}
