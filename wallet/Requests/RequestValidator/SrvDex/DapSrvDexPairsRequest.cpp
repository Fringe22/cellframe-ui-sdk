#include "DapSrvDexPairsRequest.h"

DapSrvDexPairsRequest::DapSrvDexPairsRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvDexPairsRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string nodeUrl = getNodeUrl(a_params);

    if(network.empty())
    {
        return getError("The network name is not specified");
    }
    if(nodeUrl.empty())
    {
        return getError("The node url is not specified");
    }

    std::string command = "srv_dex pairs -net " + network;

    return requestToNodeJSON(command, nodeUrl);
}
