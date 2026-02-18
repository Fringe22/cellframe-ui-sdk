#include "DapTxHistoryByTxRequest.h"
#include "Helpers/CommandKeys.h"

DapTxHistoryByTxRequest::DapTxHistoryByTxRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapTxHistoryByTxRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string txHash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    std::string nodeUrl = getNodeUrl(a_params);

    if (nodeUrl.empty())
    {
        return getError("The node url is not specified.");
    }

    if (network.empty())
    {
        return getError("The network name is not specified");
    }

    if (txHash.empty())
    {
        return getError("The transaction hash is not specified");
    }

    std::string command = "tx_history -net " + network + " -tx " + txHash;

    return requestToNodeJSON(command, nodeUrl);
}
