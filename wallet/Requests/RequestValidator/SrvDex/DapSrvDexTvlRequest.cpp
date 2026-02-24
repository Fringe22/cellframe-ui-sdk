#include "DapSrvDexTvlRequest.h"

DapSrvDexTvlRequest::DapSrvDexTvlRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvDexTvlRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string token = paramGet(a_params, Dap::KeysParam::TOKEN);
    std::string nodeUrl = getNodeUrl(a_params);

    if(network.empty())
    {
        return getError("The network name is not specified");
    }
    if(token.empty())
    {
        return getError("The token is not specified");
    }
    if(nodeUrl.empty())
    {
        return getError("The node url is not specified");
    }

    std::string command = "srv_dex tvl -net " + network + " -token " + token;

    return requestToNodeJSON(command, nodeUrl);
}
