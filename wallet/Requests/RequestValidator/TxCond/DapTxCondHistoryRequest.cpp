#include "DapTxCondHistoryRequest.h"
#include "Helpers/CommandKeys.h"

DapTxCondHistoryRequest::DapTxCondHistoryRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapTxCondHistoryRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (net.empty())
        return getError("The net is not specified.");

    std::string txHash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    if (txHash.empty())
        return getError("The tx hash is not specified.");

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "tx_cond history -net " + net + " -tx " + txHash;

    // Optional parameter: action filter (all, refill, spend)
    std::string action = paramGet(a_params, Dap::KeysParam::ACTION);
    if (!action.empty())
    {
        command += " -action " + action;
    }

    // Optional parameter: hash format
    std::string hashFormat = paramGet(a_params, Dap::KeysParam::HASH_FORMAT);
    if (!hashFormat.empty())
    {
        command += " -H " + hashFormat;
    }

    return requestToNodeJSON(command, nodeUrl);
}
