#include "DapSharedTakeRequest.h"
#include "Helpers/CommandKeys.h"

DapSharedTakeRequest::DapSharedTakeRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSharedTakeRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        nodeUrl = "local"; // Default to LOCAL_MODE if not specified

    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string txHash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    std::string toAddr = paramGet(a_params, Dap::KeysParam::ADDR);
    std::string value = paramGet(a_params, Dap::KeysParam::AMOUNT);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string hashFormat = paramGet(a_params, Dap::KeysParam::HASH_FORMAT);

    if (network.empty())
        return getError("DapSharedTakeRequest requires parameter -net");
    if (walletName.empty())
        return getError("DapSharedTakeRequest requires parameter -w");
    if (txHash.empty())
        return getError("DapSharedTakeRequest requires parameter -tx");
    if (toAddr.empty())
        return getError("DapSharedTakeRequest requires parameter -to_addr");
    if (value.empty())
        return getError("DapSharedTakeRequest requires parameter -value");
    if (fee.empty())
        return getError("DapSharedTakeRequest requires parameter -fee");

    std::string command = "wallet shared take -net " + network + " -w " + walletName + " -tx " + txHash
                          + " -to_addr " + toAddr + " -value " + value + " -fee " + fee;

    if (!hashFormat.empty())
        command += " -H " + hashFormat;

    return requestToNodeJSON(command, nodeUrl);
}
