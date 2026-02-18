#include "DapSrvStakeCheckRequest.h"
#include "Helpers/CommandKeys.h"

DapSrvStakeCheckRequest::DapSrvStakeCheckRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvStakeCheckRequest::requestToNode(const Dap::ParamMap& a_params)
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

    std::string command = "srv_stake check -net " + network + " -tx " + txHash;

    return requestToNodeJSON(command, nodeUrl);
}
